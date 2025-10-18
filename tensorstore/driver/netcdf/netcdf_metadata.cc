#include "tensorstore/driver/netcdf/netcdf_metadata.h"
#include <netcdf.h>

namespace tensorstore {
namespace internal_netcdf {

int NetCDFMetadata::OpenFile(const std::string& path, NetCDFMetadata* out) {
  int ncid = -1;
  int rc = nc_open(path.c_str(), NC_NOWRITE, &ncid);
  if (rc != NC_NOERR) return rc;
  *out = NetCDFMetadata(ncid);
  return NC_NOERR;
}

void NetCDFMetadata::close() {
  if (ncid_ >= 0) { nc_close(ncid_); ncid_ = -1; }
}

NetCDFMetadata::~NetCDFMetadata() { close(); }

}  // namespace internal_netcdf
}  // namespace tensorstore
