#pragma once
#include <string>
#include <tuple>
#include "rpp_cpp/plugin.hpp"
#include "rpp_cpp/context.hpp"
#include "map"
#include <type_traits>
#include <memory>
#include "rpp_schema/test_capability/Sample.hpp"

namespace test_capability { class ValueReader; }


namespace test_capability{

namespace hidden {
    class CapabilityConsumer_Adapter_Client;
    class CapabilityConsumer_Adapter_Server;
}

class CapabilityConsumer : public rpp::LifecyclePlugin<void> {


public:
    CapabilityConsumer() = default;
    virtual ~CapabilityConsumer() = default;

    using AdapterClient = hidden::CapabilityConsumer_Adapter_Client;
    using AdapterServer = hidden::CapabilityConsumer_Adapter_Server;


    using Sample = rpp_schema::test_capability::Sample;
    using Sample_S = rpp_schema::test_capability::Sample_Native;

    virtual void bindReader(std::shared_ptr<::test_capability::ValueReader> reader) = 0;

    virtual uint32_t readBoundValue() = 0;

    virtual std::tuple<Sample::Const, rpp::ListConst<uint32_t>, rpp::DataConst, std::string> readBoundSample(Sample::Const sample, rpp::ListConst<uint32_t> values, rpp::DataConst cells, std::string label) = 0;

    virtual std::shared_ptr<::test_capability::ValueReader> copyReader() = 0;

    virtual std::shared_ptr<::test_capability::ValueReader> getReader() = 0;


};

}  // namespace
#include "rpp_plugin_types/test_capability/ValueReader.hpp"

// Include the adapter headers explicitly when constructing communication adapters.
// Keeping their implementations separate prevents optimized native calls from
// acquiring references to the schema RPC implementations.
