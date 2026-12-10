#pragma once
#include <memory>
#include "capnp_gen/rpp_testing/test_plugin_types.capnp.h"
#include "rpp_cpp/capability_input.hpp"
namespace rpp_testing { class MotionController2D; }
namespace rpp_testing::hidden {
inline ::schema::rpp_testing::MotionController2D::Client export_capability_MotionController2D(
    std::shared_ptr<::rpp_testing::MotionController2D> provider, std::shared_ptr<void> module);
inline std::shared_ptr<::rpp_testing::MotionController2D> import_input_MotionController2D(
    ::schema::rpp_testing::MotionController2D::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module);
inline std::shared_ptr<::rpp_testing::MotionController2D> import_result_MotionController2D(
    ::schema::rpp_testing::MotionController2D::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module);
}
