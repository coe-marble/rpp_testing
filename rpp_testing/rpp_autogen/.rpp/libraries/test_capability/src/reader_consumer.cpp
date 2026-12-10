#include <rpp_plugin_types/test_capability/CapabilityConsumer.hpp>
#include <rpp_cpp/capability_input.hpp>

#include <memory>
#include <stdexcept>
#include <utility>

namespace
{
class SnapshotReader final : public test_capability::ValueReader
{
public:
  explicit SnapshotReader(std::uint32_t value)
  : value_(value)
  {}

  std::uint32_t getValue() override {return value_;}

  std::tuple<Sample::Const, rpp::ListConst<std::uint32_t>, rpp::DataConst, std::string>
  readSample(
    Sample::Const sample, rpp::ListConst<std::uint32_t> values,
    rpp::DataConst cells, std::string label) override
  {
    return {std::move(sample), std::move(values), std::move(cells), std::move(label)};
  }

private:
  const std::uint32_t value_;
};
}  // namespace

class ReaderConsumer final : public test_capability::CapabilityConsumer
{
public:
  void bindReader(std::shared_ptr<test_capability::ValueReader> reader) override
  {
    reader_ = std::move(reader);
  }

  std::uint32_t readBoundValue() override
  {
    if (!reader_) {throw std::logic_error("No reader is bound");}
    return reader_->getValue();
  }

  std::tuple<Sample::Const, rpp::ListConst<std::uint32_t>, rpp::DataConst, std::string>
  readBoundSample(
    Sample::Const sample, rpp::ListConst<std::uint32_t> values,
    rpp::DataConst cells, std::string label) override
  {
    if (!reader_) {throw std::logic_error("No reader is bound");}
    return reader_->readSample(std::move(sample), std::move(values), std::move(cells),
      std::move(label));
  }

  rpp::CallbackResult on_cleanup() override
  {
    reader_.reset();
    return {};
  }

  std::shared_ptr<test_capability::ValueReader> copyReader() override
  {
    if (!reader_) {return {};}
    std::shared_ptr<test_capability::ValueReader> snapshot =
      std::make_shared<SnapshotReader>(reader_->getValue());
    return std::static_pointer_cast<test_capability::ValueReader>(rpp::keep_capability_module(
        rpp::retain_capability_module(reinterpret_cast<const void *>(&library_marker)),
        std::move(snapshot)));
  }

  std::shared_ptr<test_capability::ValueReader> getReader() override {return reader_;}

private:
  static void library_marker() {}
  std::shared_ptr<test_capability::ValueReader> reader_;
};
