#include "tensorstore/driver/netcdf/netcdf_metadata.h"
#include <netcdf.h>
#include <iostream>
#include <string>

using tensorstore::internal_netcdf::NetCDFMetadata;

static std::string nc_error_str(int rc) {
  return rc == NC_NOERR ? "OK" : std::string(nc_strerror(rc));
}

int main(int argc, char** argv) {
  std::string path = (argc > 1) ? argv[1] : "/tmp/minimal.nc";
  NetCDFMetadata meta(-1);
  int rc = NetCDFMetadata::OpenFile(path, &meta);
  if (rc != NC_NOERR) {
    std::cerr << "netcdf smoketest: FAILED: " << nc_error_str(rc) << "\n";
    return 1;
  }
  std::cout << "netcdf smoketest: OK\n";
  return 0;
}
