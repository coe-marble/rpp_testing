#pragma once
#include "CapabilityConsumer.hpp"
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include "rpp_cpp/plugin.hpp"
#include "rpp_cpp/adapter_bases.hpp"
#include "rpp_cpp/component_call_executor.hpp"
#include "rpp_cpp/logger.hpp"
#include "rpp_cpp/plugin_runtime.capnp.h"
#include "capnp_gen/test_capability/capability.capnp.h"
#include "rpp_plugin_types/test_capability/ValueReader_Capability.hpp"

namespace test_capability::hidden{

class CapabilityConsumer_Adapter_Client
    : public test_capability::CapabilityConsumer,
      public rpp::ClientAdapter
{


private:
    static void capability_module_marker() {}
    std::shared_ptr<void> capability_module_ = rpp::retain_capability_module(
        reinterpret_cast<const void *>(&capability_module_marker));
    std::shared_ptr<rpp::ClientAdapterParams> params_;
    std::shared_ptr<rpp::RppLogger> logger_;
    rpp::ClientAdapterInfo info_;

    const kj::AsyncIoContext* io_ = nullptr;
    std::optional<std::reference_wrapper<rpp::ComponentCallExecutor>> executor_;
    ::schema::test_capability::CapabilityConsumer::Client backend_;

public:
    explicit CapabilityConsumer_Adapter_Client(
        std::shared_ptr<rpp::RppLogger> logger = nullptr)
        : params_(nullptr),
          logger_(std::move(logger)),
          backend_(nullptr)
    {
        info_.plugin_name = "test_capability::{class_name}";
        info_.plugin_type = "test_capability::CapabilityConsumer";
        info_.created_at = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch());
    }

    virtual ~CapabilityConsumer_Adapter_Client() noexcept = default;

    bool configure_adapter_client__(std::shared_ptr<rpp::ClientAdapterParams> params) override {
        if (!params) {
            throw std::invalid_argument("Params cannot be null");
        }
        params_ = params;
        info_.name = params->name;
        info_.connection_name = params->connection_name;
        if (!logger_) {
            logger_ = std::make_shared<rpp::RppLogger>(info_.name);
        }
        RPP_LOG_DEBUG(*logger_, "Configured adapter client: component=%s connection=%s.",
                      info_.name.c_str(), info_.connection_name.c_str());
        return true;
    }

    bool connect_adapter_client__(
        const rpp::RppRuntimeClientContext& context,
        std::optional<std::reference_wrapper<rpp::ComponentCallExecutor>> executor =
            std::nullopt) override
    {
        RPP_LOG_DEBUG(*logger_,
                      "Requesting component capability: component=%s connection=%s.",
                      info_.name.c_str(), info_.connection_name.c_str());
        executor_ = executor;
        io_ = &context.get_io_context();

        auto client = context.get_client();
        auto bootstrap_runtime = client.castAs<rpp::runtime::PluginRuntime>();

        auto request = bootstrap_runtime.getComponentCapabilityRequest();
        request.setName(info_.connection_name);
        try {
            auto response = request.send().wait(io_->waitScope);
            backend_ = response.getPluginRef().castAs<::schema::test_capability::CapabilityConsumer>();
            RPP_LOG_DEBUG(*logger_, "Component capability connected: component=%s.",
                          info_.name.c_str());
            return true;
        } catch (const kj::Exception& e) {
            // Try to reconnect using direct connection to the plugin server
            RPP_LOG_WARN(*logger_,
                         "Runtime capability request failed for component=%s; using direct client.",
                         info_.name.c_str());
            backend_ = client.castAs<::schema::test_capability::CapabilityConsumer>();
            return true;
        }
    }

    const rpp::ClientAdapterInfo& get_info_adapter_client__() const override {
        return info_;
    }




    rpp::CallbackResult on_configure(const rpp::ComponentContext &) override {
        return rpp::CallbackResult::failure("Remote lifecycle callbacks must be invoked through the runtime");
    }

    rpp::CallbackResult on_cleanup() override {
        return rpp::CallbackResult::failure("Remote lifecycle callbacks must be invoked through the runtime");
    }

    rpp::CallbackResult on_activate() override {
        return rpp::CallbackResult::failure("Remote lifecycle callbacks must be invoked through the runtime");
    }

    rpp::CallbackResult on_deactivate() override {
        return rpp::CallbackResult::failure("Remote lifecycle callbacks must be invoked through the runtime");
    }


    void reset() override {
        // Reset logic if needed
    }


    void bindReader(std::shared_ptr<::test_capability::ValueReader> reader) override {
        if (!executor_.has_value()) {
            RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=bindReader.",
                          info_.name.c_str());
            auto request = backend_.bindReaderRequest();
        if (reader) {request.setReader(::test_capability::hidden::export_capability_ValueReader(reader, capability_module_));}

        request.send().wait(io_->waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=bindReader.", info_.name.c_str());
        return;
        }
        return executor_->get().call([this, &reader](kj::AsyncIoContext& io) {
        RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=bindReader.",
                      info_.name.c_str());
        auto request = backend_.bindReaderRequest();
        if (reader) {request.setReader(::test_capability::hidden::export_capability_ValueReader(reader, capability_module_));}

        request.send().wait(io.waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=bindReader.", info_.name.c_str());

        });
    }

    uint32_t readBoundValue() override {
        if (!executor_.has_value()) {
            RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=readBoundValue.",
                          info_.name.c_str());
            auto request = backend_.readBoundValueRequest();


        auto response = request.send().wait(io_->waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=readBoundValue.", info_.name.c_str());
        return response.getValue();
        }
        return executor_->get().call([this](kj::AsyncIoContext& io) {
        RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=readBoundValue.",
                      info_.name.c_str());
        auto request = backend_.readBoundValueRequest();


        auto response = request.send().wait(io.waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=readBoundValue.", info_.name.c_str());
        return response.getValue();
        });
    }

    std::tuple<Sample::Const, rpp::ListConst<uint32_t>, rpp::DataConst, std::string> readBoundSample(Sample::Const sample, rpp::ListConst<uint32_t> values, rpp::DataConst cells, std::string label) override {
        if (!executor_.has_value()) {
            RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=readBoundSample.",
                          info_.name.c_str());
            auto request = backend_.readBoundSampleRequest();
        request.setSample(sample);
        request.setValues(values);
        request.setCells(cells);
        request.setLabel(kj::StringPtr(label.data(), label.size()));

        auto response = request.send().wait(io_->waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=readBoundSample.", info_.name.c_str());
        return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(response.getSample()), rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(response.getValues()), rpp::copy_capability_payload<rpp::DataConst>(response.getCells()), rpp::copy_capability_text(response.getLabel()));
        }
        return executor_->get().call([this, &sample, &values, &cells, &label](kj::AsyncIoContext& io) {
        RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=readBoundSample.",
                      info_.name.c_str());
        auto request = backend_.readBoundSampleRequest();
        request.setSample(sample);
        request.setValues(values);
        request.setCells(cells);
        request.setLabel(kj::StringPtr(label.data(), label.size()));

        auto response = request.send().wait(io.waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=readBoundSample.", info_.name.c_str());
        return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::test_capability::Sample::Const>(response.getSample()), rpp::copy_capability_payload<rpp::ListConst<uint32_t>>(response.getValues()), rpp::copy_capability_payload<rpp::DataConst>(response.getCells()), rpp::copy_capability_text(response.getLabel()));
        });
    }

    std::shared_ptr<::test_capability::ValueReader> copyReader() override {
        if (!executor_.has_value()) {
            RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=copyReader.",
                          info_.name.c_str());
            auto request = backend_.copyReaderRequest();


        auto response = request.send().wait(io_->waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=copyReader.", info_.name.c_str());
        return response.hasReader() ? ::test_capability::hidden::import_result_ValueReader(response.getReader(), io_, executor_ ? &executor_->get() : nullptr, capability_module_) : nullptr;
        }
        return executor_->get().call([this](kj::AsyncIoContext& io) {
        RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=copyReader.",
                      info_.name.c_str());
        auto request = backend_.copyReaderRequest();


        auto response = request.send().wait(io.waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=copyReader.", info_.name.c_str());
        return response.hasReader() ? ::test_capability::hidden::import_result_ValueReader(response.getReader(), io_, executor_ ? &executor_->get() : nullptr, capability_module_) : nullptr;
        });
    }

    std::shared_ptr<::test_capability::ValueReader> getReader() override {
        if (!executor_.has_value()) {
            RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=getReader.",
                          info_.name.c_str());
            auto request = backend_.getReaderRequest();


        auto response = request.send().wait(io_->waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=getReader.", info_.name.c_str());
        return response.hasReader() ? ::test_capability::hidden::import_result_ValueReader(response.getReader(), io_, executor_ ? &executor_->get() : nullptr, capability_module_) : nullptr;
        }
        return executor_->get().call([this](kj::AsyncIoContext& io) {
        RPP_LOG_DEBUG(*logger_, "Calling component: component=%s method=getReader.",
                      info_.name.c_str());
        auto request = backend_.getReaderRequest();


        auto response = request.send().wait(io.waitScope);
        RPP_LOG_DEBUG(*logger_, "Component call completed: component=%s method=getReader.", info_.name.c_str());
        return response.hasReader() ? ::test_capability::hidden::import_result_ValueReader(response.getReader(), io_, executor_ ? &executor_->get() : nullptr, capability_module_) : nullptr;
        });
    }

};

}  // namespace

