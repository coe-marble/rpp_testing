#pragma once
#include <typeinfo>
#include "CapabilityConsumer.hpp"
#include "CapabilityConsumer_Capability_fwd.hpp"
#include "rpp_plugin_types/test_capability/ValueReader_Capability_fwd.hpp"

namespace test_capability::hidden {
class CapabilityConsumer_CapabilityServer final : public ::schema::test_capability::CapabilityConsumer::Server {
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<::test_capability::CapabilityConsumer> provider_;
    std::shared_ptr<rpp::CapabilityInputScope> capability_inputs_ =
        std::make_shared<rpp::CapabilityInputScope>();
    rpp::CapabilityCallQueue capability_calls_;
public:
    CapabilityConsumer_CapabilityServer(std::shared_ptr<::test_capability::CapabilityConsumer> provider, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), provider_(std::move(provider)) {}
    ~CapabilityConsumer_CapabilityServer() noexcept {capability_inputs_->clear();}
    ::kj::Promise<void> bindReader(BindReaderContext context) override {
        auto reader = context.getParams().hasReader() ? ::test_capability::hidden::import_input_ValueReader(context.getParams().getReader(), capability_inputs_, capability_module_) : nullptr;
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, reader = std::move(reader)]() mutable {
            return backend->bindReader(std::move(reader));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> readBoundValue(ReadBoundValueContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->readBoundValue();
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setValue(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> readBoundSample(ReadBoundSampleContext context) override {
        auto sample = rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(context.getParams().getSample());
        auto values = rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(context.getParams().getValues());
        auto cells = rpp::copy_capability_payload<rpp::DataConst>(context.getParams().getCells());
        auto label = rpp::copy_capability_text(context.getParams().getLabel());
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, sample = std::move(sample), values = std::move(values), cells = std::move(cells), label = std::move(label)]() mutable {
            auto result = backend->readBoundSample(std::move(sample), std::move(values), std::move(cells), std::move(label));
            return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(static_cast<::rpp_schema::test_capability::Sample::CapnpType::Reader>(std::get<0>(result))), rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(static_cast<capnp::List<uint32_t>::Reader>(std::get<1>(result))), rpp::copy_capability_payload<rpp::DataConst>(static_cast<capnp::Data::Reader>(std::get<2>(result))), std::move(std::get<3>(result)));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setSample(std::get<0>(result));
            context.getResults().setValues(std::get<1>(result));
            context.getResults().setCells(std::get<2>(result));
            context.getResults().setLabel(kj::StringPtr(std::get<3>(result).data(), std::get<3>(result).size()));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> copyReader(CopyReaderContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->copyReader();
        }).then([context = kj::mv(context), capability_module_ = capability_module_](auto result) mutable {
            if (result) {context.getResults().setReader(::test_capability::hidden::export_capability_ValueReader(std::move(result), capability_module_));}
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> getReader(GetReaderContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->getReader();
        }).then([context = kj::mv(context), capability_module_ = capability_module_](auto result) mutable {
            if (result) {context.getResults().setReader(::test_capability::hidden::export_capability_ValueReader(std::move(result), capability_module_));}
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
};

class CapabilityConsumer_CapabilityProxy final : public ::test_capability::CapabilityConsumer {
    using Transport = rpp::CapabilityClient<::schema::test_capability::CapabilityConsumer::Client>;
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<rpp::CapabilityInputScope> scope_;
    const kj::AsyncIoContext * io_{nullptr};
    rpp::ComponentCallExecutor * executor_{nullptr};
    Transport transport_;
public:
    CapabilityConsumer_CapabilityProxy(::schema::test_capability::CapabilityConsumer::Client client,
        std::shared_ptr<rpp::CapabilityInputScope> scope, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), scope_(std::move(scope)),
      transport_(scope_->retain(kj::mv(client))) {}

    CapabilityConsumer_CapabilityProxy(::schema::test_capability::CapabilityConsumer::Client client, const kj::AsyncIoContext * io,
        rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), io_(io), executor_(executor),
      transport_(kj::mv(client), io_, executor_) {}

    // The transport owns a KJ executor whose destructor is potentially throwing.
    // The proxy must preserve the native interface's noexcept destructor.
    ~CapabilityConsumer_CapabilityProxy() noexcept override = default;

    auto wire_client() {return transport_.wire_client();}

    void bindReader(std::shared_ptr<::test_capability::ValueReader> reader) override {
        return transport_.call([this, &reader](auto & client) {
            auto request = client.bindReaderRequest();
            if (reader) {request.setReader(::test_capability::hidden::export_capability_ValueReader(reader, capability_module_));}
            return request.send().ignoreResult();
        });
    }
    uint32_t readBoundValue() override {
        return transport_.call([](auto & client) {
            auto request = client.readBoundValueRequest();

            return request.send().then([](auto response) {return response.getValue();});
        });
    }
    std::tuple<Sample::Const, rpp::ListConst<uint32_t>, rpp::DataConst, std::string> readBoundSample(Sample::Const sample, rpp::ListConst<uint32_t> values, rpp::DataConst cells, std::string label) override {
        return transport_.call([&sample, &values, &cells, &label](auto & client) {
            auto request = client.readBoundSampleRequest();
            request.setSample(sample);
            request.setValues(values);
            request.setCells(cells);
            request.setLabel(kj::StringPtr(label.data(), label.size()));
            return request.send().then([](auto response) {return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(response.getSample()), rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(response.getValues()), rpp::copy_capability_payload<rpp::DataConst>(response.getCells()), rpp::copy_capability_text(response.getLabel()));});
        });
    }
    std::shared_ptr<::test_capability::ValueReader> copyReader() override {
        return transport_.call([this](auto & client) {
            auto request = client.copyReaderRequest();

            return request.send().then([this](auto response) {return response.hasReader() ? (scope_ ? ::test_capability::hidden::import_input_ValueReader(response.getReader(), scope_, capability_module_) : ::test_capability::hidden::import_result_ValueReader(response.getReader(), io_, executor_, capability_module_)) : nullptr;});
        });
    }
    std::shared_ptr<::test_capability::ValueReader> getReader() override {
        return transport_.call([this](auto & client) {
            auto request = client.getReaderRequest();

            return request.send().then([this](auto response) {return response.hasReader() ? (scope_ ? ::test_capability::hidden::import_input_ValueReader(response.getReader(), scope_, capability_module_) : ::test_capability::hidden::import_result_ValueReader(response.getReader(), io_, executor_, capability_module_)) : nullptr;});
        });
    }
};

inline ::schema::test_capability::CapabilityConsumer::Client export_capability_CapabilityConsumer(
    std::shared_ptr<::test_capability::CapabilityConsumer> provider, std::shared_ptr<void> module) {
    if (auto * proxy = dynamic_cast<CapabilityConsumer_CapabilityProxy *>(provider.get())) {
        if (auto wire_client = proxy->wire_client()) {return std::move(*wire_client);}
    }
    // The exported object's implementation can live in a different plugin DSO.
    module = rpp::keep_capability_module(std::move(module),
        rpp::retain_capability_module(&typeid(*provider)));
    return rpp::export_capability_input(module,
        kj::heap<CapabilityConsumer_CapabilityServer>(std::move(provider), module)).castAs<::schema::test_capability::CapabilityConsumer>();
}

inline std::shared_ptr<::test_capability::CapabilityConsumer> import_input_CapabilityConsumer(
    ::schema::test_capability::CapabilityConsumer::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module) {
    std::shared_ptr<::test_capability::CapabilityConsumer> proxy =
        std::make_shared<CapabilityConsumer_CapabilityProxy>(kj::mv(client), std::move(scope), module);
    return std::static_pointer_cast<::test_capability::CapabilityConsumer>(rpp::keep_capability_module(module, std::move(proxy)));
}

inline std::shared_ptr<::test_capability::CapabilityConsumer> import_result_CapabilityConsumer(
    ::schema::test_capability::CapabilityConsumer::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module) {
    std::shared_ptr<::test_capability::CapabilityConsumer> proxy =
        std::make_shared<CapabilityConsumer_CapabilityProxy>(kj::mv(client), io, executor, module);
    return std::static_pointer_cast<::test_capability::CapabilityConsumer>(
        rpp::retain_returned_capability(module, std::move(proxy), executor));
}
}  // namespace test_capability::hidden

#include "rpp_plugin_types/test_capability/ValueReader_Capability.hpp"
