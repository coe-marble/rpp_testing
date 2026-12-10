from rpp_plugin_types.test_capability.CapabilityConsumer import CapabilityConsumer
from rpp_plugin_types.test_capability.ValueReader import ValueReader


class ReaderConsumerPy(CapabilityConsumer):
    def __init__(self):
        self._reader = None

    def bindReader(self, reader):
        self._reader = reader

    def readBoundValue(self):
        if self._reader is None:
            raise RuntimeError("No reader is bound")
        return self._reader.getValue()

    async def readBoundSample(self, sample, values, cells, label):
        if self._reader is None:
            raise RuntimeError("No reader is bound")
        return await self._reader.readSample_async(sample, list(values), cells, label)

    async def copyReader(self):
        if self._reader is None:
            return None
        return SnapshotReader(await self._reader.getValue_async())

    def getReader(self):
        return self._reader


class SnapshotReader(ValueReader):
    def __init__(self, value):
        self._value = value

    def getValue(self):
        return self._value

    def readSample(self, sample, values, cells, label):
        return sample, values, cells, label
