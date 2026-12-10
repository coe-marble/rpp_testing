
from __future__ import annotations

from typing import List, Dict, Any, Tuple
from rpp_py.plugin import Plugin
from rpp_py.context import ComponentContext
from rpp_py.lifecycle import CallbackResult
import inspect
from rpp_schema.test_capability.Sample import Sample as _Sample

class CapabilityConsumer(Plugin):

    Sample = _Sample

    
    def bindReader(self, reader: ValueReader | None, **kwargs)-> None:
        raise NotImplementedError("This method should be implemented in the plugin class.")

    async def bindReader_async(self, reader: ValueReader | None, **kwargs)-> None:
        result = self.bindReader(reader=reader, **kwargs)
        if inspect.isawaitable(result):
            return await result
        return result

    def readBoundValue(self, **kwargs)-> int:
        raise NotImplementedError("This method should be implemented in the plugin class.")

    async def readBoundValue_async(self, **kwargs)-> int:
        result = self.readBoundValue(**kwargs)
        if inspect.isawaitable(result):
            return await result
        return result

    def readBoundSample(self, sample: Sample, values: List[int], cells: bytes, label: str, **kwargs)-> Tuple[Sample, List[int], bytes, str]:
        raise NotImplementedError("This method should be implemented in the plugin class.")

    async def readBoundSample_async(self, sample: Sample, values: List[int], cells: bytes, label: str, **kwargs)-> Tuple[Sample, List[int], bytes, str]:
        result = self.readBoundSample(sample=sample, values=values, cells=cells, label=label, **kwargs)
        if inspect.isawaitable(result):
            return await result
        return result

    def copyReader(self, **kwargs)-> ValueReader | None:
        raise NotImplementedError("This method should be implemented in the plugin class.")

    async def copyReader_async(self, **kwargs)-> ValueReader | None:
        result = self.copyReader(**kwargs)
        if inspect.isawaitable(result):
            return await result
        return result

    def getReader(self, **kwargs)-> ValueReader | None:
        raise NotImplementedError("This method should be implemented in the plugin class.")

    async def getReader_async(self, **kwargs)-> ValueReader | None:
        result = self.getReader(**kwargs)
        if inspect.isawaitable(result):
            return await result
        return result



    def on_configure(self, context: ComponentContext) -> CallbackResult:
        return CallbackResult()
