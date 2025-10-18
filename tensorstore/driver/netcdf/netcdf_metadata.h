#ifndef TENSORSTORE_DRIVER_NETCDF_METADATA_H_
#define TENSORSTORE_DRIVER_NETCDF_METADATA_H_

#include <string>

namespace tensorstore {
namespace internal_netcdf {

class NetCDFMetadata {
 public:
  explicit NetCDFMetadata(int id) : ncid_(id) {}
  NetCDFMetadata(const NetCDFMetadata&) = delete;
  NetCDFMetadata& operator=(const NetCDFMetadata&) = delete;
  NetCDFMetadata(NetCDFMetadata&& other) noexcept : ncid_(other.ncid_) { other.ncid_ = -1; }
  NetCDFMetadata& operator=(NetCDFMetadata&& other) noexcept {
    if (this != &other) { if (ncid_ >= 0) close(); ncid_ = other.ncid_; other.ncid_ = -1; }
    return *this;
  }
  ~NetCDFMetadata();

  // Returns NC_NOERR on success, else a NetCDF error code.
  static int OpenFile(const std::string& path, NetCDFMetadata* out);
  int id() const { return ncid_; }

 private:
  void close();
  int ncid_ = -1;
};

}  // namespace internal_netcdf
}  // namespace tensorstore

#endif  // TENSORSTORE_DRIVER_NETCDF_METADATA_H_
