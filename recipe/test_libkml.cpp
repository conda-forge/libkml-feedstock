#include <cmath>
#include <cstdio>
#include <string>

#include "kml/dom.h"
#include "kml/engine/kmz_file.h"

int main() {
  const std::string input =
      "<kml xmlns=\"http://www.opengis.net/kml/2.2\">"
      "<Placemark><name>Windows ARM64</name><Point>"
      "<coordinates>-93.625,41.586,256</coordinates>"
      "</Point></Placemark></kml>";

  std::string errors;
  const kmldom::ElementPtr root = kmldom::Parse(input, &errors);
  if (!root || !errors.empty()) {
    return 1;
  }

  const kmldom::KmlPtr kml = kmldom::AsKml(root);
  if (!kml || !kml->has_feature()) {
    return 2;
  }

  const kmldom::PlacemarkPtr placemark =
      kmldom::AsPlacemark(kml->get_feature());
  if (!placemark || placemark->get_name() != "Windows ARM64" ||
      !placemark->has_geometry()) {
    return 3;
  }

  const kmldom::PointPtr point = kmldom::AsPoint(placemark->get_geometry());
  if (!point || !point->has_coordinates()) {
    return 4;
  }

  const kmldom::CoordinatesPtr coordinates = point->get_coordinates();
  if (!coordinates || coordinates->get_coordinates_array_size() != 1) {
    return 5;
  }

  const kmlbase::Vec3 coordinate = coordinates->get_coordinates_array_at(0);
  if (std::abs(coordinate.get_longitude() + 93.625) > 1e-12 ||
      std::abs(coordinate.get_latitude() - 41.586) > 1e-12 ||
      !coordinate.has_altitude() ||
      std::abs(coordinate.get_altitude() - 256.0) > 1e-12) {
    return 6;
  }

  const std::string serialized = kmldom::SerializeRaw(root);
  if (serialized.find("Windows ARM64") == std::string::npos ||
      serialized.find("-93.625,41.586,256") == std::string::npos) {
    return 7;
  }

  errors.clear();
  const kmldom::ElementPtr reparsed = kmldom::Parse(serialized, &errors);
  if (!reparsed || !errors.empty()) {
    return 8;
  }

  const char *archive = "native-roundtrip.kmz";
  if (!kmlengine::KmzFile::WriteKmz(archive, serialized)) return 9;
  kmlengine::KmzFilePtr kmz(kmlengine::KmzFile::OpenFromFile(archive));
  std::string restored;
  if (!kmz || !kmz->ReadKml(&restored) || restored != serialized) return 10;
  kmz.reset();
  if (std::remove(archive) != 0) return 11;
  std::puts("LibKML installed KML and KMZ round trips passed");
  return 0;
}
