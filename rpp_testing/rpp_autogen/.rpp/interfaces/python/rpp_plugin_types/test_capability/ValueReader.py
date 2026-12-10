
from __future__ import annotations

from typing import List, Dict, Any, Tuple
from rpp_py.plugin import Plugin
from rpp_py.context import ComponentContext
from rpp_py.lifecycle import CallbackResult
import inspect
from rpp_schema.test_capability.Sample import Sample as _Sample

class ValueReader(Plugin):

    Sample = _Sample

    
    def getValue(self, **kwargs)-> int:
        raise NotImplementedError("This method should be implemented in the plugin class.")

    async def getValue_async(self, **kwargs)-> int:
        result = self.getValue(**kwargs)
        if inspect.isawaitable(result):
            return await result
        return result

    def readSample(self, sample: Sample, values: List[int], cells: bytes, label: str, **kwargs)-> Tuple[Sample, List[int], bytes, str]:
        raise NotImplementedError("This method should be implemented in the plugin class.")

    async def readSample_async(self, sample: Sample, values: List[int], cells: bytes, label: str, **kwargs)-> Tuple[Sample, List[int], bytes, str]:
        result = self.readSample(sample=sample, values=values, cells=cells, label=label, **kwargs)
        if inspect.isawaitable(result):
            return await result
        return result



    def on_configure(self, context: ComponentContext) -> CallbackResult:
        return CallbackResult()
