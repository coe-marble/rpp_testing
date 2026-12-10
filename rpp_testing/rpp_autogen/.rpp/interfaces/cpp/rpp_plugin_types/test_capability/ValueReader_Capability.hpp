#pragma once
#include <typeinfo>
#include "ValueReader.hpp"
#include "ValueReader_Capability_fwd.hpp"


namespace test_capability::hidden {
class ValueReader_CapabilityServer final : public ::schema::test_capability::ValueReader::Server {
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<::test_capability::ValueReader> provider_;
    std::shared_ptr<rpp::CapabilityInputScope> capability_inputs_ =
        std::make_shared<rpp::CapabilityInputScope>();
    rpp::CapabilityCallQueue capability_calls_;
public:
    ValueReader_CapabilityServer(std::shared_ptr<::test_capability::ValueReader> provider, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), provider_(std::move(provider)) {}
    ~ValueReader_CapabilityServer() noexcept {capability_inputs_->clear();}
    ::kj::Promise<void> getValue(GetValueContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->getValue();
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setValue(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> readSample(ReadSampleContext context) override {
        auto sample = rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(context.getParams().getSample());
        auto values = rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(context.getParams().getValues());
        auto cells = rpp::copy_capability_payload<rpp::DataConst>(context.getParams().getCells());
        auto label = rpp::copy_capability_text(context.getParams().getLabel());
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, sample = std::move(sample), values = std::move(values), cells = std::move(cells), label = std::move(label)]() mutable {
            auto result = backend->readSample(std::move(sample), std::move(values), std::move(cells), std::move(label));
            return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(static_cast<::rpp_schema::test_capability::Sample::CapnpType::Reader>(std::get<0>(result))), rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(static_cast<capnp::List<uint32_t>::Reader>(std::get<1>(result))), rpp::copy_capability_payload<rpp::DataConst>(static_cast<capnp::Data::Reader>(std::get<2>(result))), std::move(std::get<3>(result)));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setSample(std::get<0>(result));
            context.getResults().setValues(std::get<1>(result));
            context.getResults().setCells(std::get<2>(result));
            context.getResults().setLabel(kj::StringPtr(std::get<3>(result).data(), std::get<3>(result).size()));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
};

class ValueReader_CapabilityProxy final : public ::test_capability::ValueReader {
    using Transport = rpp::CapabilityClient<::schema::test_capability::ValueReader::Client>;
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<rpp::CapabilityInputScope> scope_;
    const kj::AsyncIoContext * io_{nullptr};
    rpp::ComponentCallExecutor * executor_{nullptr};
    Transport transport_;
public:
    ValueReader_CapabilityProxy(::schema::test_capability::ValueReader::Client client,
        std::shared_ptr<rpp::CapabilityInputScope> scope, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), scope_(std::move(scope)),
      transport_(scope_->retain(kj::mv(client))) {}

    ValueReader_CapabilityProxy(::schema::test_capability::ValueReader::Client client, const kj::AsyncIoContext * io,
        rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), io_(io), executor_(executor),
      transport_(kj::mv(client), io_, executor_) {}

    // The transport owns a KJ executor whose destructor is potentially throwing.
    // The proxy must preserve the native interface's noexcept destructor.
    ~ValueReader_CapabilityProxy() noexcept override = default;

    auto wire_client() {return transport_.wire_client();}

    uint32_t getValue() override {
        return transport_.call([](auto & client) {
            auto request = client.getValueRequest();

            return request.send().then([](auto response) {return response.getValue();});
        });
    }
    std::tuple<Sample::Const, rpp::ListConst<uint32_t>, rpp::DataConst, std::string> readSample(Sample::Const sample, rpp::ListConst<uint32_t> values, rpp::DataConst cells, std::string label) override {
        return transport_.call([&sample, &values, &cells, &label](auto & client) {
            auto request = client.readSampleRequest();
            request.setSample(sample);
            request.setValues(values);
            request.setCells(cells);
            request.setLabel(kj::StringPtr(label.data(), label.size()));
            return request.send().then([](auto response) {return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(response.getSample()), rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(response.getValues()), rpp::copy_capability_payload<rpp::DataConst>(response.getCells()), rpp::copy_capability_text(response.getLabel()));});
        });
    }
};

inline ::schema::test_capability::ValueReader::Client export_capability_ValueReader(
    std::shared_ptr<::test_capability::ValueReader> provider, std::shared_ptr<void> module) {
    if (auto * proxy = dynamic_cast<ValueReader_CapabilityProxy *>(provider.get())) {
        if (auto wire_client = proxy->wire_client()) {return std::move(*wire_client);}
    }
    // The exported object's implementation can live in a different plugin DSO.
    module = rpp::keep_capability_module(std::move(module),
        rpp::retain_capability_module(&typeid(*provider)));
    return rpp::export_capability_input(module,
        kj::heap<ValueReader_CapabilityServer>(std::move(provider), module)).castAs<::schema::test_capability::ValueReader>();
}

inline std::shared_ptr<::test_capability::ValueReader> import_input_ValueReader(
    ::schema::test_capability::ValueReader::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module) {
    std::shared_ptr<::test_capability::ValueReader> proxy =
        std::make_shared<ValueReader_CapabilityProxy>(kj::mv(client), std::move(scope), module);
    return std::static_pointer_cast<::test_capability::ValueReader>(rpp::keep_capability_module(module, std::move(proxy)));
}

inline std::shared_ptr<::test_capability::ValueReader> import_result_ValueReader(
    ::schema::test_capability::ValueReader::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module) {
    std::shared_ptr<::test_capability::ValueReader> proxy =
        std::make_shared<ValueReader_CapabilityProxy>(kj::mv(client), io, executor, module);
    return std::static_pointer_cast<::test_capability::ValueReader>(
        rpp::retain_returned_capability(module, std::move(proxy), executor));
}
}  // namespace test_capability::hidden


