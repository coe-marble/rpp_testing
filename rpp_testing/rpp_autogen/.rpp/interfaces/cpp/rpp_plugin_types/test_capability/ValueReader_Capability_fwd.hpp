#pragma once
#include <memory>
#include "capnp_gen/test_capability/capability.capnp.h"
#include "rpp_cpp/capability_input.hpp"
namespace test_capability { class ValueReader; }
namespace test_capability::hidden {
inline ::schema::test_capability::ValueReader::Client export_capability_ValueReader(
    std::shared_ptr<::test_capability::ValueReader> provider, std::shared_ptr<void> module);
inline std::shared_ptr<::test_capability::ValueReader> import_input_ValueReader(
    ::schema::test_capability::ValueReader::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module);
inline std::shared_ptr<::test_capability::ValueReader> import_result_ValueReader(
    ::schema::test_capability::ValueReader::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module);
}
