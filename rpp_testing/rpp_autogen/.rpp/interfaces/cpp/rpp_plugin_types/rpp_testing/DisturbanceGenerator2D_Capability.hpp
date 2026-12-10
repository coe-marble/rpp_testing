#pragma once
#include <typeinfo>
#include "DisturbanceGenerator2D.hpp"
#include "DisturbanceGenerator2D_Capability_fwd.hpp"


namespace rpp_testing::hidden {
class DisturbanceGenerator2D_CapabilityServer final : public ::schema::rpp_testing::DisturbanceGenerator2D::Server {
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<::rpp_testing::DisturbanceGenerator2D> provider_;
    std::shared_ptr<rpp::CapabilityInputScope> capability_inputs_ =
        std::make_shared<rpp::CapabilityInputScope>();
    rpp::CapabilityCallQueue capability_calls_;
public:
    DisturbanceGenerator2D_CapabilityServer(std::shared_ptr<::rpp_testing::DisturbanceGenerator2D> provider, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), provider_(std::move(provider)) {}
    ~DisturbanceGenerator2D_CapabilityServer() noexcept {capability_inputs_->clear();}
    ::kj::Promise<void> step(StepContext context) override {
        auto state = rpp::copy_capability_payload<::rpp_schema::rpp_common::Pose2D::Const>(context.getParams().getState());
        auto dt = context.getParams().getDt();
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, state = std::move(state), dt = std::move(dt)]() mutable {
            auto result = backend->step(std::move(state), std::move(dt));
            return rpp::copy_capability_payload<::rpp_schema::rpp_common::Pose2D::Const>(static_cast<::rpp_schema::rpp_common::Pose2D::CapnpType::Reader>(result));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setState_disturbed(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> validate(ValidateContext context) override {
        auto state = rpp::copy_capability_payload<::rpp_schema::rpp_common::Pose2D::Const>(context.getParams().getState());
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, state = std::move(state)]() mutable {
            return backend->validate(std::move(state));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setOk(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> setData(SetDataContext context) override {
        auto data = rpp::copy_capability_payload<rpp::DataConst>(context.getParams().getData());
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, data = std::move(data)]() mutable {
            return backend->setData(std::move(data));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setOk(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> getData(GetDataContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            auto result = backend->getData();
            return rpp::copy_capability_payload<rpp::DataConst>(static_cast<capnp::Data::Reader>(result));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setData(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
};

class DisturbanceGenerator2D_CapabilityProxy final : public ::rpp_testing::DisturbanceGenerator2D {
    using Transport = rpp::CapabilityClient<::schema::rpp_testing::DisturbanceGenerator2D::Client>;
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<rpp::CapabilityInputScope> scope_;
    const kj::AsyncIoContext * io_{nullptr};
    rpp::ComponentCallExecutor * executor_{nullptr};
    Transport transport_;
public:
    DisturbanceGenerator2D_CapabilityProxy(::schema::rpp_testing::DisturbanceGenerator2D::Client client,
        std::shared_ptr<rpp::CapabilityInputScope> scope, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), scope_(std::move(scope)),
      transport_(scope_->retain(kj::mv(client))) {}

    DisturbanceGenerator2D_CapabilityProxy(::schema::rpp_testing::DisturbanceGenerator2D::Client client, const kj::AsyncIoContext * io,
        rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), io_(io), executor_(executor),
      transport_(kj::mv(client), io_, executor_) {}

    // The transport owns a KJ executor whose destructor is potentially throwing.
    // The proxy must preserve the native interface's noexcept destructor.
    ~DisturbanceGenerator2D_CapabilityProxy() noexcept override = default;

    auto wire_client() {return transport_.wire_client();}

    Pose2D::Const step(Pose2D::Const state, double dt) override {
        return transport_.call([&state, &dt](auto & client) {
            auto request = client.stepRequest();
            request.setState(state);
            request.setDt(dt);
            return request.send().then([](auto response) {return rpp::copy_capability_payload<::rpp_schema::rpp_common::Pose2D::Const>(response.getState_disturbed());});
        });
    }
    bool validate(Pose2D::Const state) override {
        return transport_.call([&state](auto & client) {
            auto request = client.validateRequest();
            request.setState(state);
            return request.send().then([](auto response) {return response.getOk();});
        });
    }
    bool setData(rpp::DataConst data) override {
        return transport_.call([&data](auto & client) {
            auto request = client.setDataRequest();
            request.setData(data);
            return request.send().then([](auto response) {return response.getOk();});
        });
    }
    rpp::DataConst getData() override {
        return transport_.call([](auto & client) {
            auto request = client.getDataRequest();

            return request.send().then([](auto response) {return rpp::copy_capability_payload<rpp::DataConst>(response.getData());});
        });
    }
};

inline ::schema::rpp_testing::DisturbanceGenerator2D::Client export_capability_DisturbanceGenerator2D(
    std::shared_ptr<::rpp_testing::DisturbanceGenerator2D> provider, std::shared_ptr<void> module) {
    if (auto * proxy = dynamic_cast<DisturbanceGenerator2D_CapabilityProxy *>(provider.get())) {
        if (auto wire_client = proxy->wire_client()) {return std::move(*wire_client);}
    }
    // The exported object's implementation can live in a different plugin DSO.
    module = rpp::keep_capability_module(std::move(module),
        rpp::retain_capability_module(&typeid(*provider)));
    return rpp::export_capability_input(module,
        kj::heap<DisturbanceGenerator2D_CapabilityServer>(std::move(provider), module)).castAs<::schema::rpp_testing::DisturbanceGenerator2D>();
}

inline std::shared_ptr<::rpp_testing::DisturbanceGenerator2D> import_input_DisturbanceGenerator2D(
    ::schema::rpp_testing::DisturbanceGenerator2D::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module) {
    std::shared_ptr<::rpp_testing::DisturbanceGenerator2D> proxy =
        std::make_shared<DisturbanceGenerator2D_CapabilityProxy>(kj::mv(client), std::move(scope), module);
    return std::static_pointer_cast<::rpp_testing::DisturbanceGenerator2D>(rpp::keep_capability_module(module, std::move(proxy)));
}

inline std::shared_ptr<::rpp_testing::DisturbanceGenerator2D> import_result_DisturbanceGenerator2D(
    ::schema::rpp_testing::DisturbanceGenerator2D::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module) {
    std::shared_ptr<::rpp_testing::DisturbanceGenerator2D> proxy =
        std::make_shared<DisturbanceGenerator2D_CapabilityProxy>(kj::mv(client), io, executor, module);
    return std::static_pointer_cast<::rpp_testing::DisturbanceGenerator2D>(
        rpp::retain_returned_capability(module, std::move(proxy), executor));
}
}  // namespace rpp_testing::hidden


