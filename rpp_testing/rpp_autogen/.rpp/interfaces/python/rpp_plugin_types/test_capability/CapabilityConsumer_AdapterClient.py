
from __future__ import annotations

from typing import List, Dict, Any, Tuple
import capnp
import rpp_py.capnp_schema as capnp_schema
from rpp_py.rpp_runtime_client_context import RppRuntimeClientContext
from rpp_py.component_call_executor import ComponentCallExecutor
from rpp_py.adapter_info import AdapterClientParams, AdapterClientInfo
from rpp_py.interface_capability import CallbackExecutor, export_capability, import_capability
from rpp_py.logger import RppLogger
from rpp_plugin_types.test_capability.CapabilityConsumer import CapabilityConsumer
from rpp_py.plugin_runtime import RuntimeConstants
from rpp_py.lifecycle import CallbackResult
import asyncio
from rpp_schema.test_capability.Sample import Sample as _Sample

def _to_capnp_value(value):
    return capnp_schema.to_capnp_value(value, convert_readers=True)

class CapabilityConsumer_AdapterClient(CapabilityConsumer):
    Sample = _Sample

    def on_configure(self, context) -> CallbackResult:
        return CallbackResult.failure("Remote lifecycle callbacks must be invoked through the runtime")

    def on_cleanup(self) -> CallbackResult:
        return CallbackResult.failure("Remote lifecycle callbacks must be invoked through the runtime")

    def on_activate(self) -> CallbackResult:
        return CallbackResult.failure("Remote lifecycle callbacks must be invoked through the runtime")

    def on_deactivate(self) -> CallbackResult:
        return CallbackResult.failure("Remote lifecycle callbacks must be invoked through the runtime")

    def __init__(self, logger: RppLogger | None = None):
        self._adapter_client_params: AdapterClientParams = None
        self._logger = logger
        self._client = None
        self._runtime = None
        self._component_call_executor = None
        self._owned_component_call_executor = None
        self._runtime_client_context = None
        self._owns_runtime_client_context = False
        self._caller_loop = None
        self._returned_capability = None

    def configure_adapter_client__(self, adapter_client_params: AdapterClientParams):
        self._adapter_client_params = adapter_client_params
        self._adapter_client_info = AdapterClientInfo()
        self._adapter_client_info.plugin_name = adapter_client_params.plugin_name
        self._adapter_client_info.name = adapter_client_params.name \
            if adapter_client_params.name else \
                f"{adapter_client_params.plugin_name}_adapter_client"
        self._adapter_client_info.connection_name = adapter_client_params.connection_name \
            if adapter_client_params.connection_name else \
                f"{adapter_client_params.plugin_name}_connection"
        if self._logger is None:
            self._logger = RppLogger(self._adapter_client_info.name)

    def connect_adapter_client__(
            self, context: RppRuntimeClientContext, executor=None):
        if self._adapter_client_params is None:
            raise RuntimeError("Adapter client params is not configured. Please call configure_adapter_client__() first.")
        owns_runtime_client_context = executor is None
        owned_executor = None
        if owns_runtime_client_context:
            if context.is_started:
                raise RuntimeError(
                    "An adapter-owned executor requires an unstarted runtime context.")
            owned_executor = ComponentCallExecutor()
            owned_executor.start()
            executor = owned_executor

        self._configure_adapter_client_connection__(
            context, executor, owns_runtime_client_context, owned_executor)
        try:
            return executor.call(self._connect_adapter_client_on_executor__())
        except Exception:
            try:
                executor.call(self._disconnect_adapter_client_on_executor__())
            finally:
                if owned_executor is not None:
                    owned_executor.stop()
            raise

    async def _connect_adapter_client_with_executor__(
            self, context: RppRuntimeClientContext, executor):
        if self._adapter_client_params is None:
            raise RuntimeError("Adapter client params is not configured. Please call configure_adapter_client__() first.")
        self._configure_adapter_client_connection__(
            context, executor, False, None)
        return await self._connect_adapter_client_on_executor__()

    async def connect_adapter_client_async(self, context: RppRuntimeClientContext):
        if self._adapter_client_params is None:
            raise RuntimeError("Configure adapter client parameters before connecting.")
        self._configure_adapter_client_connection__(context, None, not context.is_started, None)
        self._caller_loop = asyncio.get_running_loop()
        try:
            return await self._connect_adapter_client_on_executor__()
        except Exception:
            try:
                await self._disconnect_adapter_client_on_executor__()
            except Exception as error:
                self._logger.error(f"Async component connection rollback failed: {error!r}")
            raise

    async def disconnect_adapter_client_async(self):
        if self._caller_loop is None:
            raise RuntimeError("This component client is not owned by the calling asyncio loop.")
        if asyncio.get_running_loop() is not self._caller_loop:
            raise RuntimeError("Use the asyncio loop that owns this component client.")
        await self._disconnect_adapter_client_on_executor__()

    def _configure_adapter_client_connection__(
            self, context: RppRuntimeClientContext, executor,
            owns_runtime_client_context: bool, owned_executor):
        self._runtime_client_context = context
        self._component_call_executor = executor
        self._owns_runtime_client_context = owns_runtime_client_context
        self._owned_component_call_executor = owned_executor
        self._caller_loop = None

    async def _connect_adapter_client_on_executor__(self):
        if self._owns_runtime_client_context:
            connected, error = await self._runtime_client_context.start()
            if not connected:
                raise RuntimeError("Failed to connect adapter client runtime.") from error
        self._runtime = self._runtime_client_context.get_runtime()

        runtime_class = RuntimeConstants.get_capnp_schema().PluginRuntime
        self._runtime_client = self._runtime_client_context.get_client().cast_as(runtime_class)
        interface_class = capnp_schema.get_client_class("test_capability::CapabilityConsumer", "capability.capnp")
        try:
            capability = await self._runtime_client.getComponentCapability(
                self._adapter_client_info.connection_name)
            # Cap'n Proto represents an ``AnyPointer`` capability result as a
            # dynamic object reader. Convert that reader to the concrete
            # interface first; ``cast_as()`` is only available once it is a
            # capability client.
            self._client = capability.pluginRef.as_interface(interface_class)
        except capnp.KjException:
            # Standalone adapter servers expose the typed capability as their
            # bootstrap interface; component hosts expose PluginRuntime.
            self._logger.warning(
                "Runtime capability request failed; using direct adapter client.")
            self._runtime_client = None
            self._client = self._runtime_client_context.get_client().cast_as(
                interface_class)
        return True

    def disconnect_adapter_client__(self):
        if self._caller_loop is not None:
            raise RuntimeError("Use disconnect_adapter_client_async for an asyncio-owned client.")
        executor = self._component_call_executor
        if executor is None:
            return
        owned_executor = self._owned_component_call_executor
        try:
            executor.call(self._disconnect_adapter_client_on_executor__())
        finally:
            if owned_executor is not None:
                owned_executor.stop()

    async def _disconnect_adapter_client_on_executor__(self):
        if self._returned_capability is not None:
            self._returned_capability.close()
            self._returned_capability = None
        self._adapter_client_params = None
        self._client = None
        self._runtime = None
        self._component_call_executor = None
        if self._owns_runtime_client_context and \
                self._runtime_client_context is not None:
            await self._runtime_client_context.stop()
        self._runtime_client_context = None
        self._owns_runtime_client_context = False
        self._owned_component_call_executor = None
        self._caller_loop = None


    def decode_lifecycle_state__(self, schema_id, payload):
        if schema_id:
            return CallbackResult.failure("This plugin does not accept lifecycle state"), None
        return CallbackResult(), None

    def encode_lifecycle_state__(self, state, wire):
        if state is not None:
            return CallbackResult.failure("This plugin does not accept lifecycle state")
        wire.schemaId = 0
        return CallbackResult()

    def _wire_client(self):
        if self._returned_capability is not None:
            return self._returned_capability.get()
        return self._client

    def _attach_wire_capability(self, lease, executor, loop):
        self._returned_capability = lease
        self._component_call_executor = executor
        self._caller_loop = loop

    def _borrow_wire_capability(self):
        if self._returned_capability is not None:
            return self._returned_capability.borrow()
        if (self._runtime_client_context is not None
                and asyncio.get_running_loop() is self._runtime_client_context._loop):
            return self._client
        return None

    def _import_returned_capability(self, wire_client, library, interface):
        if self._returned_capability is not None:
            lease = self._returned_capability.retain_related(wire_client)
        else:
            lease = self._runtime_client_context.retain_returned_capability(wire_client)
        return import_capability(lease, library, interface, logger=self._logger,
                                 executor=self._component_call_executor, loop=self._caller_loop)

    
    def bindReader(self, reader: ValueReader | None, **kwargs)-> None:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                raise RuntimeError("Use bindReader_async for a client owned by an asyncio loop.")
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        return self._component_call_executor.call(
            self._bindReader_on_executor__(reader=reader))

    async def bindReader_async(self, reader: ValueReader | None, **kwargs)-> None:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                if asyncio.get_running_loop() is not self._caller_loop:
                    if self._returned_capability is None:
                        raise RuntimeError("Use the asyncio loop that owns this component client.")
                    return await asyncio.wrap_future(
                        CallbackExecutor(self._caller_loop).submit(
                            self._bindReader_on_executor__(reader=reader)))
                return await self._bindReader_on_executor__(reader=reader)
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        executor = self._component_call_executor
        # Only async callers on the connection loop can skip the handoff.
        if isinstance(executor, ComponentCallExecutor) and executor.owns_current_loop():
            return await self._bindReader_on_executor__(reader=reader)
        return await asyncio.wrap_future(
            executor.submit(self._bindReader_on_executor__(reader=reader)))

    async def _bindReader_on_executor__(self, reader: ValueReader | None, **kwargs)-> None:
        client = self._wire_client()
        if client is None:
            raise RuntimeError("Client is not configured. Please call configure_adapter_client__() first.")
        self._logger.debug(
            f"Calling component: component={self._adapter_client_info.name!r}, "
            f"method='bindReader'.")
        wire_arguments = {}
        wire_fields = client.schema.methods_inherited['bindReader'].param_type.fields
        if reader is not None:
            wire_arguments['reader'] = export_capability(reader, 'test_capability', 'ValueReader', self._logger, wire_schema=wire_fields['reader'].schema)
        response = await client.bindReader(**wire_arguments)
        self._logger.debug(
            f"Component call completed: component={self._adapter_client_info.name!r}, "
            f"method='bindReader'.")
        return None

    def readBoundValue(self, **kwargs)-> int:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                raise RuntimeError("Use readBoundValue_async for a client owned by an asyncio loop.")
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        return self._component_call_executor.call(
            self._readBoundValue_on_executor__())

    async def readBoundValue_async(self, **kwargs)-> int:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                if asyncio.get_running_loop() is not self._caller_loop:
                    if self._returned_capability is None:
                        raise RuntimeError("Use the asyncio loop that owns this component client.")
                    return await asyncio.wrap_future(
                        CallbackExecutor(self._caller_loop).submit(
                            self._readBoundValue_on_executor__()))
                return await self._readBoundValue_on_executor__()
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        executor = self._component_call_executor
        # Only async callers on the connection loop can skip the handoff.
        if isinstance(executor, ComponentCallExecutor) and executor.owns_current_loop():
            return await self._readBoundValue_on_executor__()
        return await asyncio.wrap_future(
            executor.submit(self._readBoundValue_on_executor__()))

    async def _readBoundValue_on_executor__(self, **kwargs)-> int:
        client = self._wire_client()
        if client is None:
            raise RuntimeError("Client is not configured. Please call configure_adapter_client__() first.")
        self._logger.debug(
            f"Calling component: component={self._adapter_client_info.name!r}, "
            f"method='readBoundValue'.")
        
        response = await client.readBoundValue()
        self._logger.debug(
            f"Component call completed: component={self._adapter_client_info.name!r}, "
            f"method='readBoundValue'.")
        return response.value

    def readBoundSample(self, sample: Sample, values: List[int], cells: bytes, label: str, **kwargs)-> Tuple[Sample, List[int], bytes, str]:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                raise RuntimeError("Use readBoundSample_async for a client owned by an asyncio loop.")
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        return self._component_call_executor.call(
            self._readBoundSample_on_executor__(sample=sample, values=values, cells=cells, label=label))

    async def readBoundSample_async(self, sample: Sample, values: List[int], cells: bytes, label: str, **kwargs)-> Tuple[Sample, List[int], bytes, str]:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                if asyncio.get_running_loop() is not self._caller_loop:
                    if self._returned_capability is None:
                        raise RuntimeError("Use the asyncio loop that owns this component client.")
                    return await asyncio.wrap_future(
                        CallbackExecutor(self._caller_loop).submit(
                            self._readBoundSample_on_executor__(sample=sample, values=values, cells=cells, label=label)))
                return await self._readBoundSample_on_executor__(sample=sample, values=values, cells=cells, label=label)
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        executor = self._component_call_executor
        # Only async callers on the connection loop can skip the handoff.
        if isinstance(executor, ComponentCallExecutor) and executor.owns_current_loop():
            return await self._readBoundSample_on_executor__(sample=sample, values=values, cells=cells, label=label)
        return await asyncio.wrap_future(
            executor.submit(self._readBoundSample_on_executor__(sample=sample, values=values, cells=cells, label=label)))

    async def _readBoundSample_on_executor__(self, sample: Sample, values: List[int], cells: bytes, label: str, **kwargs)-> Tuple[Sample, List[int], bytes, str]:
        client = self._wire_client()
        if client is None:
            raise RuntimeError("Client is not configured. Please call configure_adapter_client__() first.")
        self._logger.debug(
            f"Calling component: component={self._adapter_client_info.name!r}, "
            f"method='readBoundSample'.")
        
        response = await client.readBoundSample(sample=_to_capnp_value(sample), values=_to_capnp_value(values), cells=_to_capnp_value(cells), label=_to_capnp_value(label))
        self._logger.debug(
            f"Component call completed: component={self._adapter_client_info.name!r}, "
            f"method='readBoundSample'.")
        return (response.sample, response.values, response.cells, response.label)

    def copyReader(self, **kwargs)-> ValueReader | None:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                raise RuntimeError("Use copyReader_async for a client owned by an asyncio loop.")
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        return self._component_call_executor.call(
            self._copyReader_on_executor__())

    async def copyReader_async(self, **kwargs)-> ValueReader | None:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                if asyncio.get_running_loop() is not self._caller_loop:
                    if self._returned_capability is None:
                        raise RuntimeError("Use the asyncio loop that owns this component client.")
                    return await asyncio.wrap_future(
                        CallbackExecutor(self._caller_loop).submit(
                            self._copyReader_on_executor__()))
                return await self._copyReader_on_executor__()
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        executor = self._component_call_executor
        # Only async callers on the connection loop can skip the handoff.
        if isinstance(executor, ComponentCallExecutor) and executor.owns_current_loop():
            return await self._copyReader_on_executor__()
        return await asyncio.wrap_future(
            executor.submit(self._copyReader_on_executor__()))

    async def _copyReader_on_executor__(self, **kwargs)-> ValueReader | None:
        client = self._wire_client()
        if client is None:
            raise RuntimeError("Client is not configured. Please call configure_adapter_client__() first.")
        self._logger.debug(
            f"Calling component: component={self._adapter_client_info.name!r}, "
            f"method='copyReader'.")
        
        response = await client.copyReader()
        self._logger.debug(
            f"Component call completed: component={self._adapter_client_info.name!r}, "
            f"method='copyReader'.")
        return self._import_returned_capability(response.reader, 'test_capability', 'ValueReader') if response._has('reader') else None

    def getReader(self, **kwargs)-> ValueReader | None:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                raise RuntimeError("Use getReader_async for a client owned by an asyncio loop.")
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        return self._component_call_executor.call(
            self._getReader_on_executor__())

    async def getReader_async(self, **kwargs)-> ValueReader | None:
        if self._component_call_executor is None:
            if self._caller_loop is not None:
                if asyncio.get_running_loop() is not self._caller_loop:
                    if self._returned_capability is None:
                        raise RuntimeError("Use the asyncio loop that owns this component client.")
                    return await asyncio.wrap_future(
                        CallbackExecutor(self._caller_loop).submit(
                            self._getReader_on_executor__()))
                return await self._getReader_on_executor__()
            raise RuntimeError(
                "Client is not connected. Call connect_adapter_client__() first.")
        executor = self._component_call_executor
        # Only async callers on the connection loop can skip the handoff.
        if isinstance(executor, ComponentCallExecutor) and executor.owns_current_loop():
            return await self._getReader_on_executor__()
        return await asyncio.wrap_future(
            executor.submit(self._getReader_on_executor__()))

    async def _getReader_on_executor__(self, **kwargs)-> ValueReader | None:
        client = self._wire_client()
        if client is None:
            raise RuntimeError("Client is not configured. Please call configure_adapter_client__() first.")
        self._logger.debug(
            f"Calling component: component={self._adapter_client_info.name!r}, "
            f"method='getReader'.")
        
        response = await client.getReader()
        self._logger.debug(
            f"Component call completed: component={self._adapter_client_info.name!r}, "
            f"method='getReader'.")
        return self._import_returned_capability(response.reader, 'test_capability', 'ValueReader') if response._has('reader') else None

