
#pragma once

#include "CapabilityConsumer.hpp"
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <chrono>
#include "rpp_cpp/plugin.hpp"
#include "capnp_gen/test_capability/capability.capnp.h"
#include "rpp_cpp/adapter_bases.hpp"
#include "rpp_cpp/capnp_server.hpp"
#include "rpp_cpp/context.hpp"
#include "rpp_cpp/logger.hpp"
#include "rpp_plugin_types/test_capability/ValueReader_Capability.hpp"

namespace test_capability::hidden{

class CapabilityConsumer_Adapter_Server
    : public rpp::ServerAdapter,
      public ::schema::test_capability::CapabilityConsumer::Server
{

private:
    static void capability_module_marker() {}
    std::shared_ptr<void> capability_module_ = rpp::retain_capability_module(
        reinterpret_cast<const void *>(&capability_module_marker));
    test_capability::CapabilityConsumer* backend_;
    std::shared_ptr<rpp::ServerAdapterParams> params_ = nullptr;
    std::shared_ptr<rpp::RppLogger> logger_;
    rpp::ServerAdapterInfo info_;
    std::unique_ptr<rpp::runtime::CapnpServer> rpc_server_ = nullptr;
    std::shared_ptr<rpp::CapabilityInputScope> capability_inputs_ = std::make_shared<rpp::CapabilityInputScope>();
    rpp::CapabilityCallQueue capability_calls_;

public:

    explicit CapabilityConsumer_Adapter_Server(
        std::shared_ptr<rpp::RppLogger> logger = nullptr)
        : backend_(nullptr),
          logger_(std::move(logger))
    {
        info_.plugin_type = "test_capability::CapabilityConsumer";
        info_.created_at = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch());
    }

    capnp::Capability::Client create_capability_adapter_server__() override {
        RPP_LOG_DEBUG(*logger_, "Creating component capability: component=%s.",
                      info_.name.c_str());
        kj::Own<::schema::test_capability::CapabilityConsumer::Server> owned_server(
            static_cast<::schema::test_capability::CapabilityConsumer::Server*>(this),
            kj::NullDisposer::instance
        );
        return capnp::Capability::Client(std::move(owned_server));
    }

    void start_adapter_server__(kj::AsyncIoContext& io, std::string host, uint16_t port) override {
        if (!backend_) {
            throw std::runtime_error("RPC server is not initialized. Call configure_adapter_server__ first.");
        }
        auto server_cap = create_capability_adapter_server__();
        rpc_server_ = std::make_unique<rpp::runtime::CapnpServer>(io, host, port, server_cap);
        RPP_LOG_DEBUG(*logger_, "Started adapter RPC server: component=%s host=%s port=%d.",
                      info_.name.c_str(), host.c_str(), port);
    }

    bool configure_adapter_server__(std::shared_ptr<rpp::ServerAdapterParams> params) override {
        if (!params) {
            throw std::invalid_argument("Params cannot be null");
        }
        if (backend_ && backend_ != params->backend.get()) {capability_inputs_->clear();}
        params_ = params;
        info_.name = params->name;
        info_.plugin_name = params->plugin_name;
        info_.connection_name = params->connection_name;
        backend_ = dynamic_cast<test_capability::CapabilityConsumer*>(params->backend.get());
        if (!logger_) {
            logger_ = std::make_shared<rpp::RppLogger>(info_.name);
        }
        RPP_LOG_DEBUG(*logger_, "Configured adapter server: component=%s connection=%s.",
                      info_.name.c_str(), info_.connection_name.c_str());
        return true;
    }

    void close_adapter_server__() override {
        capability_inputs_->clear();
        RPP_LOG_DEBUG(*logger_, "Stopping adapter RPC server: component=%s.",
                      info_.name.c_str());
        rpc_server_.reset();
    }

    const rpp::ServerAdapterInfo& get_info_adapter_server__() const override {
        return info_;
    }


    virtual ~CapabilityConsumer_Adapter_Server() noexcept = default;



    ::kj::Promise<void> bindReader(BindReaderContext context) override {
        auto reader = context.getParams().hasReader() ? ::test_capability::hidden::import_input_ValueReader(context.getParams().getReader(), capability_inputs_, capability_module_) : nullptr;
        auto backend = std::dynamic_pointer_cast<test_capability::CapabilityConsumer>(params_->backend);
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, reader = std::move(reader)]() mutable {
            return backend->bindReader(std::move(reader));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> readBoundValue(ReadBoundValueContext context) override {
        auto backend = std::dynamic_pointer_cast<test_capability::CapabilityConsumer>(params_->backend);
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
        auto backend = std::dynamic_pointer_cast<test_capability::CapabilityConsumer>(params_->backend);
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
        auto backend = std::dynamic_pointer_cast<test_capability::CapabilityConsumer>(params_->backend);
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->copyReader();
        }).then([context = kj::mv(context), capability_module_ = capability_module_](auto result) mutable {
            if (result) {context.getResults().setReader(::test_capability::hidden::export_capability_ValueReader(std::move(result), capability_module_));}
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> getReader(GetReaderContext context) override {
        auto backend = std::dynamic_pointer_cast<test_capability::CapabilityConsumer>(params_->backend);
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->getReader();
        }).then([context = kj::mv(context), capability_module_ = capability_module_](auto result) mutable {
            if (result) {context.getResults().setReader(::test_capability::hidden::export_capability_ValueReader(std::move(result), capability_module_));}
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
};

}  // namespace

