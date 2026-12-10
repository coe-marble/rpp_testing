#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <tuple>
#include "rpp_cpp/list_definitions.hpp"
#include "rpp_schema/test_capability/Sample.hpp"

namespace test_capability {
class ValueReader {
public:
    virtual ~ValueReader() = default;
    using Sample = rpp_schema::test_capability::Sample;
    using Sample_S = rpp_schema::test_capability::Sample_Native;
    virtual uint32_t getValue() = 0;

    virtual std::tuple<Sample::Const, rpp::ListConst<uint32_t>, rpp::DataConst, std::string> readSample(Sample::Const sample, rpp::ListConst<uint32_t> values, rpp::DataConst cells, std::string label) = 0;

};
}  // namespace test_capability

