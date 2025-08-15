/************************************************************/
/*    NAME: Christopher Gagner                              */
/*    FILE: main.cpp                                        */
/*    DATE: 2025-08-17                                      */
/************************************************************/

#include <iostream>
#include <string>

#include "MOOS/libMOOSGeodesy/MOOSGeodesy.h"

#include <string>
#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <vector>

enum class ConvertType
{
  LL_2_UTM,
  UTM_2_LL,
  LL_2_LG,
  LG_2_LL,
  UNKNOWN
};

class LatLon
{
public:
  LatLon(const double &lat = 0.0, const double &lon = 0.0) : lat_(lat), lon_(lon) {}

  double lat() const { return lat_; }
  double lon() const { return lon_; }

  bool set(double lat, double lon)
  {
    if (lat < -90.0 || lat > 90.0)
      return false;
    if (lon < -180.0 || lon > 180.0)
      return false;
    lat_ = lat;
    lon_ = lon;
    return true;
  }

  /**
   * Parse from a string like "42.3581,-71.0636"
   * Whitespace is ignored. Throws std::invalid_argument on error.
   */
  static bool parse(LatLon &pos, const std::string &str)
  {
    std::istringstream iss(str);
    iss >> std::ws; // skip leading whitespace

    double lat, lon;
    char comma;

    if (!(iss >> lat))
      return false;
    iss >> std::ws;

    if (!(iss >> comma) || comma != ',')
      return false;
    iss >> std::ws;

    if (!(iss >> lon))
      return false;

    return pos.set(lat, lon);
  }

  /**
   * Parse a list from a string like:
   * "42.3581,-71.0636: 40.7128,-74.0060"
   * Returns vector<LatLon>.
   */
  static bool parse_list(std::vector<LatLon> &points, const std::string &str)
  {
    std::string token;
    std::istringstream ss(str);

    while (std::getline(ss, token, ':'))
    {
      if (!token.empty())
      {
        LatLon pos;
        if (LatLon::parse(pos, token))
        {
          points.push_back(pos);
        }
        else
        {
          return false;
        }
      }
    }

    return true;
  }

  std::string to_string(int precision = 6) const
  {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision)
        << lat_ << "," << lon_;
    return oss.str();
  }

private:
  double lat_;
  double lon_;
};

class LocalCoord
{
public:
  LocalCoord(const double &x = 0.0, const double &y = 0.0) : x_(x), y_(x) {}

  double x() const { return x_; }
  double y() const { return y_; }

  bool set(double x, double y)
  {

    x_ = x;
    y_ = y;
    return true;
  }

  /**
   * Parse from a string like "42.3581,-71.0636"
   */
  static bool parse(LocalCoord &pos, const std::string &str)
  {
    std::istringstream iss(str);
    iss >> std::ws; // skip leading whitespace

    double x, y;
    char comma;

    if (!(iss >> x))
      return false;
    iss >> std::ws;

    if (!(iss >> comma) || comma != ',')
      return false;
    iss >> std::ws;

    if (!(iss >> y))
      return false;

    return pos.set(x, y);
  }

  /**
   * Parse a list from a string like:
   * "42.3581,-71.0636: 40.7128,-74.0060"
   * Returns vector<LocalCoord>.
   */
  static bool parse_list(std::vector<LocalCoord> &points, const std::string &str)
  {
    std::string token;
    std::istringstream ss(str);

    while (std::getline(ss, token, ':'))
    {
      if (!token.empty())
      {
        LocalCoord pos;
        if (LocalCoord::parse(pos, token))
        {
          points.push_back(pos);
        }
        else
        {
          return false;
        }
      }
    }

    return true;
  }

  std::string to_string(int precision = 6) const
  {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision)
        << x_ << "," << y_;
    return oss.str();
  }

private:
  double x_;
  double y_;
};

void showReleaseInfoAndExit()
{
  exit(0);
}

void showHelpAndExit(const int &exit_status = 0)
{
  std::cout
      << "Usage: " << std::endl
      << "   uGeoConvert --init <orign-lat,origin-lon> [OPTIONS]" << std::endl
      << "Options: " << std::endl
      << "    --ll2utm <lat1,lon1:lat2,lon2>   Convert Lat-Lon to Local-UTM" << std::endl
      << "    --ll2lg <lat1,lon1:lat2,lon2>   Convert Lat-Lon to Local-Grid" << std::endl
      << "    --utm2ll <x1,y1:x2,y2>   Convert Local-UTM to Lat-Lon" << std::endl
      << "    --lg2ll <x1,y1:x2,y2>   Convert Local-Grid to Lat-Lon" << std::endl
      << "Notes:" << std::endl
      << "   1. Lists are colon separated x-y or lat-lon comma separated pairs." << std::endl
      << std::endl
      << std::endl
      << "Example: " << std::endl
      << "   uGeoConvert --init 40.5,-70.5 --ll2utm 40.4,-70.5:40.6,-70.5"
      << std::endl;
  exit(exit_status);
}

void convert(CMOOSGeodesy &geodesy, ConvertType convert_type, const LatLon &point)
{
  double x = 0.0;
  double y = 0.0;

  bool result = false;
  switch (convert_type)
  {
  case ConvertType::LL_2_UTM:
    result = geodesy.LatLong2LocalUTM(point.lat(), point.lon(), y, x);
    break;
  case ConvertType::LL_2_LG:
    result = geodesy.LatLong2LocalGrid(point.lat(), point.lon(), y, x);
    break;
  default:
    break;
  }

  if (!result)
  {
    std::cerr << "ERROR! Failed to convert point: " << point.to_string() << std::endl;
    exit(1);
  }

  std::cout << x << "," << y;
}

void convert(CMOOSGeodesy &geodesy, ConvertType convert_type, const LocalCoord &point)
{
  double lat = 0.0;
  double lon = 0.0;

  bool result = false;
  switch (convert_type)
  {

  case ConvertType::UTM_2_LL:
    result = geodesy.UTM2LatLong(point.x(), point.y(), lat, lon);
    break;
  case ConvertType::LG_2_LL:
    result = geodesy.LocalGrid2LatLong(point.x(), point.y(), lat, lon);
    break;
  default:
    break;
  }

  if (!result)
  {
    std::cerr << "ERROR! Failed to convert point: " << point.to_string() << std::endl;
    exit(1);
  }

  std::cout << lat << "," << lon;
}

template <class T>
void convert(const LatLon &origin, ConvertType convert_type, const std::vector<T> &points)
{
  CMOOSGeodesy geodesy;

  geodesy.Initialise(origin.lat(), origin.lon());

  for (auto it = points.begin(); it != points.end(); ++it)
  {
    bool last = (std::next(it) == points.end());
    auto &point = *it;
    convert(geodesy, convert_type, point);

    if (!last)
    {
      std::cout << ":";
    }
  }
  std::cout << std::endl;
}

int main(int argc, char *argv[])
{
  std::string points_str = "";
  std::string init_str = "";
  ConvertType convert_type = ConvertType::UNKNOWN;
  for (int i = 1; i < argc; i++)
  {
    std::string argi = argv[i];
    if ((argi == "-v") || (argi == "--version") || (argi == "-version"))
    {
      showReleaseInfoAndExit();
    }
    else if ((argi == "-h") || (argi == "--help") || (argi == "-help"))
    {
      showHelpAndExit();
    }
    else if (argi == "--init")
    {
      init_str = argv[++i];
    }
    else if (argi == "--ll2utm")
    {
      convert_type = ConvertType::LL_2_UTM;
    }
    else if (argi == "--utm2ll")
    {
      convert_type = ConvertType::UTM_2_LL;
    }
    else if (argi == "--ll2lg")
    {
      convert_type = ConvertType::LL_2_LG;
    }
    else if (argi == "--lg2ll")
    {
      convert_type = ConvertType::LG_2_LL;
    }
    else
    {
      points_str = argi;
    }
  }

  if (init_str.empty())
  {
    std::cerr << "ERROR! Must provide initial origin location." << std::endl;

    showHelpAndExit(1);
  }

  if (points_str.empty())
  {
    std::cerr << "ERROR! Must provide list of points to convert." << std::endl;
    showHelpAndExit(1);
  }

  if (convert_type == ConvertType::UNKNOWN)
  {
    std::cerr << "ERROR! Must provide a conversion type" << std::endl;
    showHelpAndExit(1);
  }

  LatLon origin;

  if (!LatLon::parse(origin, init_str))
  {
    std::cerr << "ERROR! Failed to parse initial origin location:" << init_str << std::endl;
    exit(2);
  }

  if (convert_type == ConvertType::LL_2_LG || convert_type == ConvertType::LL_2_UTM)
  {
    std::vector<LatLon> points;
    if (!LatLon::parse_list(points, points_str))
    {
      std::cerr << "ERROR! Failed to parse points to convert:" << points_str << std::endl;
      exit(2);
    }
    convert(origin, convert_type, points);
  }
  else
  {

    std::vector<LocalCoord> points;
    if (!LocalCoord::parse_list(points, points_str))
    {
      std::cerr << "ERROR! Failed to parse points to convert:" << points_str << std::endl;
      exit(2);
    }
    convert(origin, convert_type, points);
  }

  return (0);
}
