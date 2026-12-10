@0xbfbbfe0ab8cf36c8;
using Cxx = import "/capnp/c++.capnp";
$Cxx.namespace("schema::test_capability");

using Anot = import "../rpp_common/anot.capnp";

struct Sample {
  label @0 :Text;
  values @1 :List(UInt32);
  cells @2 :Data;
}

interface ValueReader {
  getValue @0 () -> (value :UInt32);
  readSample @1 (sample :Sample, values :List(UInt32), cells :Data, label :Text)
      -> (sample :Sample, values :List(UInt32), cells :Data, label :Text);
}

interface CapabilityConsumer $Anot.plugin("CapabilityConsumer") {
  bindReader @0 (reader :ValueReader) -> ();
  readBoundValue @1 () -> (value :UInt32);
  readBoundSample @2 (sample :Sample, values :List(UInt32), cells :Data, label :Text)
      -> (sample :Sample, values :List(UInt32), cells :Data, label :Text);
  copyReader @3 () -> (reader :ValueReader);
  getReader @4 () -> (reader :ValueReader);
}