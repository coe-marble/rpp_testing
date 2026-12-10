#pragma once
#include <memory>
#include "capnp_gen/test_capability/capability.capnp.h"
#include "rpp_cpp/capability_input.hpp"
namespace test_capability { class CapabilityConsumer; }
namespace test_capability::hidden {
inline ::schema::test_capability::CapabilityConsumer::Client export_capability_CapabilityConsumer(
    std::shared_ptr<::test_capability::CapabilityConsumer> provider, std::shared_ptr<void> module);
inline std::shared_ptr<::test_capability::CapabilityConsumer> import_input_CapabilityConsumer(
    ::schema::test_capability::CapabilityConsumer::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module);
inline std::shared_ptr<::test_capability::CapabilityConsumer> import_result_CapabilityConsumer(
    ::schema::test_capability::CapabilityConsumer::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module);
}
