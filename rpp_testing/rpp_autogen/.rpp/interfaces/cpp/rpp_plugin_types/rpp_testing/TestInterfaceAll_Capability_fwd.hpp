#pragma once
#include <memory>
#include "capnp_gen/rpp_testing/test_plugin_types.capnp.h"
#include "rpp_cpp/capability_input.hpp"
namespace rpp_testing { class TestInterfaceAll; }
namespace rpp_testing::hidden {
inline ::schema::rpp_testing::TestInterfaceAll::Client export_capability_TestInterfaceAll(
    std::shared_ptr<::rpp_testing::TestInterfaceAll> provider, std::shared_ptr<void> module);
inline std::shared_ptr<::rpp_testing::TestInterfaceAll> import_input_TestInterfaceAll(
    ::schema::rpp_testing::TestInterfaceAll::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module);
inline std::shared_ptr<::rpp_testing::TestInterfaceAll> import_result_TestInterfaceAll(
    ::schema::rpp_testing::TestInterfaceAll::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module);
}
