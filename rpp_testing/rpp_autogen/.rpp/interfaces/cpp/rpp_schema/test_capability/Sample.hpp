#pragma once
#include <rpp_cpp/list_definitions.hpp>
#include <string>
#include <vector>
#include <map>
#include "capnp_gen/test_capability/capability.capnp.h"
#include <capnp/message.h>
#include <capnp/serialize-packed.h>
#include <memory>
#include <utility>



namespace rpp_schema::test_capability{


struct Sample_Native {

    std::string label;
    std::vector<uint32_t> values;
    std::vector<uint8_t> cells;

    static constexpr const char* struct_name() noexcept { return "Sample"; }
    template<typename Visitor>
    void reflect(Visitor&& visitor) {
        visitor("label", label);
        visitor("values", values);
        visitor("cells", cells);
    }
};


class Sample {
public:


    class Const {

        private:
            schema::test_capability::Sample::Reader reader_;
            std::unique_ptr<capnp::MallocMessageBuilder> orphaned_msg_builder_;
            std::shared_ptr<void> message_lifetime_;
        public:
            Const(schema::test_capability::Sample::Reader reader,
                  std::shared_ptr<void> lifetime = nullptr)
            : reader_(reader), message_lifetime_(std::move(lifetime)) {}
            virtual ~Const() = default;
            Const(const Sample& main_wrapper);
            Const(Sample&& main_wrapper)
            : reader_(main_wrapper.builder_.asReader()),
              orphaned_msg_builder_(std::move(main_wrapper.msg_builder_)) {}

            Const(Const&& other) noexcept
            : reader_(other.reader_),
              orphaned_msg_builder_(std::move(other.orphaned_msg_builder_)),
              message_lifetime_(std::move(other.message_lifetime_)) {}

            Const& operator=(Const&& other) noexcept {
                if (this != &other) {
                    reader_ = other.reader_;
                    orphaned_msg_builder_ = std::move(other.orphaned_msg_builder_);
                    message_lifetime_ = std::move(other.message_lifetime_);
                }
                return *this;
            }

            Const(const Const& other) = delete;
            Const& operator=(const Const& other) = delete;

            operator schema::test_capability::Sample::Reader() const { return reader_; }
            Const shallow_copy() const {
                return Const(this->reader_, this->message_lifetime_);
            }
            static Const from_wire(schema::test_capability::Sample::Reader reader) {
                // The reader can include child data and fields from newer schemas.
                const auto words = rpp::message_segment_words(reader.totalSize().wordCount);
                auto message = std::make_unique<capnp::MallocMessageBuilder>(words);
                message->setRoot(reader);
                schema::test_capability::Sample::Reader copied_reader =
                    message->getRoot<schema::test_capability::Sample>();
                Const result(copied_reader);
                result.orphaned_msg_builder_ = std::move(message);
                return result;
            }
        using List = rpp::ListConst<Sample>;

            inline std::string label() const { return reader_.getLabel().cStr(); }


            inline rpp::ListConst<uint32_t> values() const { return rpp::ListConst<uint32_t>{reader_.getValues(), message_lifetime_}; }


            inline rpp::DataConst cells() const {
                return rpp::DataConst(reader_.getCells(), message_lifetime_);
            }


            Sample_Native as_struct() const {

                std::vector<uint32_t> values_vec;
                auto capnp_values = reader_.getValues();
                values_vec.reserve(capnp_values.size());
                for (size_t i = 0; i < capnp_values.size(); ++i) {
                    values_vec.push_back(capnp_values[i]);
                }


                return Sample_Native{
                    reader_.getLabel(),
                    std::move(values_vec),

                    std::vector<uint8_t>(reader_.getCells().begin(), reader_.getCells().end()),

                
                };
            }
    };


    private:
        friend class Const;
        std::unique_ptr<capnp::MallocMessageBuilder> msg_builder_;
        schema::test_capability::Sample::Builder builder_;

    public:
        using List = rpp::List<Sample>;

        struct label_Proxy {
            private:
                schema::test_capability::Sample::Builder& builder_;
            public:
                label_Proxy(schema::test_capability::Sample::Builder& builder) : builder_(builder) {}
                operator std::string() const { return builder_.getLabel().cStr(); }
                label_Proxy& operator=(std::string value) {
                    builder_.setLabel(value);
                    return *this;
                }
        };

        struct cells_Proxy {
            private:
                schema::test_capability::Sample::Builder& builder_;
            public:
                cells_Proxy(schema::test_capability::Sample::Builder& builder) : builder_(builder) {}
                operator rpp::Data() const { return builder_.getCells(); }
                cells_Proxy& operator=(rpp::Data value) {
                    builder_.setCells(value);
                    return *this;
                }
        };

    public:
        using IsRppStruct = void;
        using CapnpType = schema::test_capability::Sample;
        Sample() : Sample(0) {}
        // The hint includes the root pointer and any anticipated child storage.
        explicit Sample(std::uint64_t initial_segment_words)
            : msg_builder_(std::make_unique<capnp::MallocMessageBuilder>(
                  rpp::message_segment_words(
                      default_content_words(), initial_segment_words))),
              builder_(msg_builder_->initRoot<schema::test_capability::Sample>()) {}
        Sample(schema::test_capability::Sample::Builder builder)
            : msg_builder_(nullptr), builder_(builder) {}

        virtual ~Sample() = default;

        // Move constructor and move assignment operator
        Sample(Sample&&) = default;
        Sample& operator=(Sample&&) = default;
        // Delete copy constructor and copy assignment operator
        Sample(const Sample&) = delete;
        Sample& operator=(const Sample&) = delete;

    private:
        static std::uint64_t default_content_words() {
            return std::uint64_t{capnp::sizeInWords<CapnpType>()};
        }
    public:

        label_Proxy label() { return label_Proxy{builder_}; }
        std::string label() const { return builder_.asReader().getLabel(); }

        rpp::List<uint32_t> values() { return rpp::List<uint32_t>{builder_.getValues(),
                [builder = builder_](size_t new_size) mutable {
                    return builder.initValues(new_size);
                }
            };
        }
        rpp::ListConst<uint32_t> values() const { return rpp::ListConst<uint32_t>{builder_.asReader().getValues()}; }

        rpp::Data cells() {
            return rpp::Data{builder_.getCells(),
                [builder = builder_](size_t new_size) mutable {
                    return builder.initCells(new_size);
                }
            };
        }
        rpp::DataConst cells() const { return rpp::DataConst{builder_.asReader().getCells()}; }

        Sample_Native as_struct() const {

            std::vector<uint32_t> values_vec;
            auto capnp_values = builder_.asReader().getValues();
            values_vec.reserve(capnp_values.size());
            for (size_t i = 0; i < capnp_values.size(); ++i) {
                values_vec.push_back(capnp_values[i]);
            }


            return Sample_Native{
                builder_.asReader().getLabel(),
                std::move(values_vec),

                std::vector<uint8_t>(builder_.asReader().getCells().begin(), builder_.asReader().getCells().end()),

                
            };
        }

        Sample::Const as_const() const {
            return Sample::Const(builder_.asReader());
        }

};

inline Sample::Const::Const(const Sample& main_wrapper)
    : reader_(const_cast<schema::test_capability::Sample::Builder&>(main_wrapper.builder_).asReader()) {}

}  // namespace test_capability
