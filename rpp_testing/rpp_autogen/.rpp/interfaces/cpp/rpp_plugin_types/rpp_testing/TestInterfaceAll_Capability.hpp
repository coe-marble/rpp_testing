#pragma once
#include <typeinfo>
#include "TestInterfaceAll.hpp"
#include "TestInterfaceAll_Capability_fwd.hpp"


namespace rpp_testing::hidden {
class TestInterfaceAll_CapabilityServer final : public ::schema::rpp_testing::TestInterfaceAll::Server {
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<::rpp_testing::TestInterfaceAll> provider_;
    std::shared_ptr<rpp::CapabilityInputScope> capability_inputs_ =
        std::make_shared<rpp::CapabilityInputScope>();
    rpp::CapabilityCallQueue capability_calls_;
public:
    TestInterfaceAll_CapabilityServer(std::shared_ptr<::rpp_testing::TestInterfaceAll> provider, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), provider_(std::move(provider)) {}
    ~TestInterfaceAll_CapabilityServer() noexcept {capability_inputs_->clear();}
    ::kj::Promise<void> funcEmpty(FuncEmptyContext /* context */) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->funcEmpty();
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithSimpleParams(FuncWithSimpleParamsContext context) override {
        auto paramFloat = context.getParams().getParamFloat();
        auto paramBool = context.getParams().getParamBool();
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, paramFloat = std::move(paramFloat), paramBool = std::move(paramBool)]() mutable {
            return backend->funcWithSimpleParams(std::move(paramFloat), std::move(paramBool));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResultFloat(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithStructParam(FuncWithStructParamContext context) override {
        auto paramStruct1 = rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const>(context.getParams().getParamStruct1());
        auto paramStruct2 = rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct2::Const>(context.getParams().getParamStruct2());
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, paramStruct1 = std::move(paramStruct1), paramStruct2 = std::move(paramStruct2)]() mutable {
            auto result = backend->funcWithStructParam(std::move(paramStruct1), std::move(paramStruct2));
            return rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const>(static_cast<::rpp_schema::rpp_testing::TestStruct1::CapnpType::Reader>(result));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResultStruct1(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithListParam(FuncWithListParamContext context) override {
        auto paramListFloat = rpp::copy_capability_payload<rpp::ListConst<double>>(context.getParams().getParamListFloat());
        auto paramListStruct = rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const::List>(context.getParams().getParamListStruct());
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, paramListFloat = std::move(paramListFloat), paramListStruct = std::move(paramListStruct)]() mutable {
            auto result = backend->funcWithListParam(std::move(paramListFloat), std::move(paramListStruct));
            return rpp::copy_capability_payload<rpp::ListConst<double>>(static_cast<capnp::List<double>::Reader>(result));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResultList(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithListOfStructParam(FuncWithListOfStructParamContext context) override {
        auto paramListStruct = rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const::List>(context.getParams().getParamListStruct());
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend, paramListStruct = std::move(paramListStruct)]() mutable {
            auto result = backend->funcWithListOfStructParam(std::move(paramListStruct));
            return rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct2::Const::List>(static_cast<capnp::List<::rpp_schema::rpp_testing::TestStruct2::CapnpType>::Reader>(result));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResultListStruct2(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithMultipleSimpleReturns(FuncWithMultipleSimpleReturnsContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->funcWithMultipleSimpleReturns();
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResultFloat(std::get<0>(result));
            context.getResults().setResultBool(std::get<1>(result));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithMultipleStructReturns(FuncWithMultipleStructReturnsContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            auto result = backend->funcWithMultipleStructReturns();
            return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const>(static_cast<::rpp_schema::rpp_testing::TestStruct1::CapnpType::Reader>(std::get<0>(result))), rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct2::Const>(static_cast<::rpp_schema::rpp_testing::TestStruct2::CapnpType::Reader>(std::get<1>(result))));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResultStruct1(std::get<0>(result));
            context.getResults().setResultStruct2(std::get<1>(result));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithMultipleListReturns(FuncWithMultipleListReturnsContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            auto result = backend->funcWithMultipleListReturns();
            return std::make_tuple(rpp::copy_capability_payload<rpp::ListConst<double>>(static_cast<capnp::List<double>::Reader>(std::get<0>(result))), rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const::List>(static_cast<capnp::List<::rpp_schema::rpp_testing::TestStruct1::CapnpType>::Reader>(std::get<1>(result))));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResultListFloat(std::get<0>(result));
            context.getResults().setResultListStruct(std::get<1>(result));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithInterfaceReturn(FuncWithInterfaceReturnContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->funcWithInterfaceReturn();
        }).then([context = kj::mv(context), capability_module_ = capability_module_](auto result) mutable {
            if (result) {context.getResults().setResult(::rpp_testing::hidden::export_capability_TestInterfaceAll(std::move(result), capability_module_));}
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithTextReturn(FuncWithTextReturnContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            return backend->funcWithTextReturn();
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResult(kj::StringPtr(result.data(), result.size()));
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
    ::kj::Promise<void> funcWithDataReturn(FuncWithDataReturnContext context) override {
        auto backend = provider_;
        if (!backend) {throw KJ_EXCEPTION(FAILED, "Capability consumer is unavailable");}
        auto completion = capability_calls_.submit(capability_module_, [backend]() mutable {
            auto result = backend->funcWithDataReturn();
            return rpp::copy_capability_payload<rpp::DataConst>(static_cast<capnp::Data::Reader>(result));
        }).then([context = kj::mv(context)](auto result) mutable {
            context.getResults().setResult(result);
        });
        return rpp::retain_capability_call(capability_module_, kj::mv(completion));
}
    
};

class TestInterfaceAll_CapabilityProxy final : public ::rpp_testing::TestInterfaceAll {
    using Transport = rpp::CapabilityClient<::schema::rpp_testing::TestInterfaceAll::Client>;
    std::shared_ptr<void> capability_module_;
    std::shared_ptr<rpp::CapabilityInputScope> scope_;
    const kj::AsyncIoContext * io_{nullptr};
    rpp::ComponentCallExecutor * executor_{nullptr};
    Transport transport_;
public:
    TestInterfaceAll_CapabilityProxy(::schema::rpp_testing::TestInterfaceAll::Client client,
        std::shared_ptr<rpp::CapabilityInputScope> scope, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), scope_(std::move(scope)),
      transport_(scope_->retain(kj::mv(client))) {}

    TestInterfaceAll_CapabilityProxy(::schema::rpp_testing::TestInterfaceAll::Client client, const kj::AsyncIoContext * io,
        rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module)
    : capability_module_(std::move(module)), io_(io), executor_(executor),
      transport_(kj::mv(client), io_, executor_) {}

    // The transport owns a KJ executor whose destructor is potentially throwing.
    // The proxy must preserve the native interface's noexcept destructor.
    ~TestInterfaceAll_CapabilityProxy() noexcept override = default;

    auto wire_client() {return transport_.wire_client();}

    void funcEmpty() override {
        return transport_.call([](auto & client) {
            auto request = client.funcEmptyRequest();

            return request.send().ignoreResult();
        });
    }
    double funcWithSimpleParams(double paramFloat, bool paramBool) override {
        return transport_.call([&paramFloat, &paramBool](auto & client) {
            auto request = client.funcWithSimpleParamsRequest();
            request.setParamFloat(paramFloat);
            request.setParamBool(paramBool);
            return request.send().then([](auto response) {return response.getResultFloat();});
        });
    }
    TestStruct1::Const funcWithStructParam(TestStruct1::Const paramStruct1, TestStruct2::Const paramStruct2) override {
        return transport_.call([&paramStruct1, &paramStruct2](auto & client) {
            auto request = client.funcWithStructParamRequest();
            request.setParamStruct1(paramStruct1);
            request.setParamStruct2(paramStruct2);
            return request.send().then([](auto response) {return rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const>(response.getResultStruct1());});
        });
    }
    rpp::ListConst<double> funcWithListParam(rpp::ListConst<double> paramListFloat, TestStruct1::Const::List paramListStruct) override {
        return transport_.call([&paramListFloat, &paramListStruct](auto & client) {
            auto request = client.funcWithListParamRequest();
            request.setParamListFloat(paramListFloat);
            request.setParamListStruct(paramListStruct);
            return request.send().then([](auto response) {return rpp::copy_capability_payload<rpp::ListConst<double>>(response.getResultList());});
        });
    }
    TestStruct2::Const::List funcWithListOfStructParam(TestStruct1::Const::List paramListStruct) override {
        return transport_.call([&paramListStruct](auto & client) {
            auto request = client.funcWithListOfStructParamRequest();
            request.setParamListStruct(paramListStruct);
            return request.send().then([](auto response) {return rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct2::Const::List>(response.getResultListStruct2());});
        });
    }
    std::tuple<double, bool> funcWithMultipleSimpleReturns() override {
        return transport_.call([](auto & client) {
            auto request = client.funcWithMultipleSimpleReturnsRequest();

            return request.send().then([](auto response) {return std::make_tuple(response.getResultFloat(), response.getResultBool());});
        });
    }
    std::tuple<TestStruct1::Const, TestStruct2::Const> funcWithMultipleStructReturns() override {
        return transport_.call([](auto & client) {
            auto request = client.funcWithMultipleStructReturnsRequest();

            return request.send().then([](auto response) {return std::make_tuple(rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const>(response.getResultStruct1()), rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct2::Const>(response.getResultStruct2()));});
        });
    }
    std::tuple<rpp::ListConst<double>, TestStruct1::Const::List> funcWithMultipleListReturns() override {
        return transport_.call([](auto & client) {
            auto request = client.funcWithMultipleListReturnsRequest();

            return request.send().then([](auto response) {return std::make_tuple(rpp::copy_capability_payload<rpp::ListConst<double>>(response.getResultListFloat()), rpp::copy_capability_payload<::rpp_schema::rpp_testing::TestStruct1::Const::List>(response.getResultListStruct()));});
        });
    }
    std::shared_ptr<::rpp_testing::TestInterfaceAll> funcWithInterfaceReturn() override {
        return transport_.call([this](auto & client) {
            auto request = client.funcWithInterfaceReturnRequest();

            return request.send().then([this](auto response) {return response.hasResult() ? (scope_ ? ::rpp_testing::hidden::import_input_TestInterfaceAll(response.getResult(), scope_, capability_module_) : ::rpp_testing::hidden::import_result_TestInterfaceAll(response.getResult(), io_, executor_, capability_module_)) : nullptr;});
        });
    }
    std::string funcWithTextReturn() override {
        return transport_.call([](auto & client) {
            auto request = client.funcWithTextReturnRequest();

            return request.send().then([](auto response) {return rpp::copy_capability_text(response.getResult());});
        });
    }
    rpp::DataConst funcWithDataReturn() override {
        return transport_.call([](auto & client) {
            auto request = client.funcWithDataReturnRequest();

            return request.send().then([](auto response) {return rpp::copy_capability_payload<rpp::DataConst>(response.getResult());});
        });
    }
};

inline ::schema::rpp_testing::TestInterfaceAll::Client export_capability_TestInterfaceAll(
    std::shared_ptr<::rpp_testing::TestInterfaceAll> provider, std::shared_ptr<void> module) {
    if (auto * proxy = dynamic_cast<TestInterfaceAll_CapabilityProxy *>(provider.get())) {
        if (auto wire_client = proxy->wire_client()) {return std::move(*wire_client);}
    }
    // The exported object's implementation can live in a different plugin DSO.
    module = rpp::keep_capability_module(std::move(module),
        rpp::retain_capability_module(&typeid(*provider)));
    return rpp::export_capability_input(module,
        kj::heap<TestInterfaceAll_CapabilityServer>(std::move(provider), module)).castAs<::schema::rpp_testing::TestInterfaceAll>();
}

inline std::shared_ptr<::rpp_testing::TestInterfaceAll> import_input_TestInterfaceAll(
    ::schema::rpp_testing::TestInterfaceAll::Client client, std::shared_ptr<rpp::CapabilityInputScope> scope,
    std::shared_ptr<void> module) {
    std::shared_ptr<::rpp_testing::TestInterfaceAll> proxy =
        std::make_shared<TestInterfaceAll_CapabilityProxy>(kj::mv(client), std::move(scope), module);
    return std::static_pointer_cast<::rpp_testing::TestInterfaceAll>(rpp::keep_capability_module(module, std::move(proxy)));
}

inline std::shared_ptr<::rpp_testing::TestInterfaceAll> import_result_TestInterfaceAll(
    ::schema::rpp_testing::TestInterfaceAll::Client client, const kj::AsyncIoContext * io,
    rpp::ComponentCallExecutor * executor, std::shared_ptr<void> module) {
    std::shared_ptr<::rpp_testing::TestInterfaceAll> proxy =
        std::make_shared<TestInterfaceAll_CapabilityProxy>(kj::mv(client), io, executor, module);
    return std::static_pointer_cast<::rpp_testing::TestInterfaceAll>(
        rpp::retain_returned_capability(module, std::move(proxy), executor));
}
}  // namespace rpp_testing::hidden


