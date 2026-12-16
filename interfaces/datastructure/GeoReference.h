/**
 * @copyright Copyright (c) 2026 B-com http://www.b-com.com/
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef SOLAR_GEOREFERENCE_H
#define SOLAR_GEOREFERENCE_H

#include <core/SerializationDefinitions.h>
#include <core/SolARFrameworkDefinitions.h>
#include <datastructure/MathDefinitions.h>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>

namespace SolAR {
namespace datastructure {

/**
 * @enum GeoReferenceMethod
 * @brief <B>How the georeference was obtained.</B>
 */
enum class GeoReferenceMethod : std::uint8_t {
    UNSET,              ///< not set yet: in-memory default only, rejected by GeoReference::isValid and never part of the georef schema
    GNSS_FIT,           ///< fitted from GNSS readings
    MARKER_MEASURED,    ///< from markers with surveyed positions
    DEVICE_ALIGNMENT,   ///< from the capture device's own geo alignment
    FROM_MAP            ///< inherited from another georeferenced map
};

/**
 * @enum HeightSource
 * @brief <B>Where the height value came from.</B>
 *
 * The height itself is always stored as an ellipsoidal WGS-84 height. MAPS and BUILDING_PLANS give
 * an altitude above a vertical datum instead, so they require a HeightConversion; the conversion is
 * optional for GNSS and UNKNOWN.
 */
enum class HeightSource : std::uint8_t {
    UNKNOWN,            ///< "UNKNOWN" origin of the height value not known (default)
    GNSS,               ///< "GNSS" height obtained from satellite positioning system (e.g. GPS)
    MAPS,               ///< "MAPS" altitude read from a map or a digital elevation model (e.g. IGN maps, Copernicus DEM, SRTM)
    BUILDING_PLANS      ///< "BUILDING_PLANS" level taken from building or survey plans, expressed in a national vertical datum (e.g. NGF-IGN69)
};

/**
 * @enum GeoidModel
 * @brief <B>Geoid model used to convert a non-ellipsoidal altitude into an ellipsoidal height.</B>
 */
enum class GeoidModel : std::uint8_t {
    RAF20,              ///< "RAF20" French geoid grid, for maps or plans in NGF-IGN69
    EGM2008,            ///< "EGM2008" global geoid, for Copernicus DEM or other data using EGM2008
    EGM96,              ///< "EGM96" global geoid, for SRTM or other data using EGM96
    DEVICE_BUILTIN      ///< "DEVICE_BUILTIN" altitude above mean sea level reported by a device (e.g. a smartphone), which applied its own built-in geoid model without saying which one
};

/**
 * @enum MapUpAxis
 * @brief <B>Which axis of a gravity-aligned map points up.</B>
 *
 * It also fixes the map "right" and "forward" axes, with right x forward = up.
 * The heading of the map is the compass bearing of its <B>forward</B> axis.
 *
 * | value      | right | forward | example                                                                         |
 * |------------|-------|---------|---------------------------------------------------------------------------------|
 * | Z_UP       | +X    | +Y      | geo / robotics convention (ENU itself)                                          |
 * | MINUS_Z_UP | +X    | -Y      | marker on the floor with Z into the floor                                       |
 * | Y_UP       | +X    | -Z      | OpenGL convention, wall marker mounted upside down                              |
 * | MINUS_Y_UP | +X    | +Z      | OpenCV camera convention, wall marker mounted upright (Z points into the wall)  |
 * | X_UP       | +Y    | +Z      | wall marker rotated by 90 degrees counterclockwise, seen facing it              |
 * | MINUS_X_UP | +Y    | -Z      | wall marker rotated by 90 degrees clockwise, seen facing it                     |
 *
 * The wall marker examples assume the usual marker frame: X right, Y down and Z into the wall when the
 * marker is upright. The heading of an upright wall marker is then the bearing of the direction into the
 * wall, opposite to the direction the wall faces: a marker on a wall facing South has a heading of 0.
 */
enum class MapUpAxis : std::uint8_t {
    Z_UP,           ///< +Z up: right +X, forward +Y
    MINUS_Z_UP,     ///< -Z up: right +X, forward -Y
    Y_UP,           ///< +Y up: right +X, forward -Z
    MINUS_Y_UP,     ///< -Y up (Y points down): right +X, forward +Z
    X_UP,           ///< +X up: right +Y, forward +Z
    MINUS_X_UP      ///< -X up: right +Y, forward -Z
};

/**
 * @brief GeoReferenceMethod to string
 * @param[in] method the GeoReferenceMethod to convert
 * @return the name of the value, as used in the georef schema (UNSET is not a schema value)
 * @throws std::invalid_argument if the value is not a valid GeoReferenceMethod
 */
std::string toString(GeoReferenceMethod method);

/**
 * @brief String to GeoReferenceMethod
 * @param[in] method the schema string to parse, e.g. "GNSS_FIT" (case-insensitive)
 * @return the parsed value, or std::nullopt if the string is not a schema value ("UNSET" is not one)
 */
std::optional<GeoReferenceMethod> parseGeoReferenceMethod(const std::string& method);

/**
 * @brief HeightSource to string
 * @param[in] source the HeightSource to convert
 * @return the name of the value, as used in the georef schema
 * @throws std::invalid_argument if the value is not a valid HeightSource
 */
std::string toString(HeightSource source);

/**
 * @brief String to HeightSource
 * @param[in] source the schema string to parse, e.g. "MAPS" (case-insensitive)
 * @return the parsed value, or std::nullopt if the string is not a known value
 */
std::optional<HeightSource> parseHeightSource(const std::string& source);

/**
 * @brief GeoidModel to string
 * @param[in] model the GeoidModel to convert
 * @return the name of the value, as used in the georef schema
 * @throws std::invalid_argument if the value is not a valid GeoidModel
 */
std::string toString(GeoidModel model);

/**
 * @brief String to GeoidModel
 * @param[in] model the schema string to parse, e.g. "RAF20" (case-insensitive)
 * @return the parsed value, or std::nullopt if the string is not a known value
 */
std::optional<GeoidModel> parseGeoidModel(const std::string& model);

/**
 * @struct GeoPosition
 * @brief <B>A position on the WGS-84 ellipsoid.</B>
 */
struct GeoPosition {
    double lat = 0.0;   ///< latitude in degrees, in [-90, 90]
    double lon = 0.0;   ///< longitude in degrees, in [-180, 180]
    double h = 0.0;     ///< height in metres above the WGS-84 ellipsoid

    /**
     * @brief Boost serialization of the position
     * @param[in,out] ar the archive to save to or load from
     * @param[in] version the version of the archive (unused)
     */
    template <typename Archive>
    void serialize(Archive &ar, const unsigned int /* version */) { ar & lat; ar & lon; ar & h; }
};

/**
 * @struct GeoPose
 * @brief <B>A geopose (OGC GeoPose "Basic-Quaternion"): a WGS-84 position plus an orientation
 * expressed relative to the local East-North-Up frame at that position.</B>
 */
struct GeoPose {
    GeoPosition position;                                               ///< WGS-84 position
    Maths::Quaterniond quaternion = Maths::Quaterniond::Identity();     ///< orientation relative to the local East-North-Up frame

    /**
     * @brief Boost serialization of the geopose
     * @param[in,out] ar the archive to save to or load from
     * @param[in] version the version of the archive (unused)
     */
    template <typename Archive>
    void serialize(Archive &ar, const unsigned int /* version */)
    {
        ar & position;
        // Eigen types have no Boost serialization: the quaternion is stored as its 4 coefficients (x, y, z, w)
        ar & boost::serialization::make_array(quaternion.coeffs().data(), 4);
    }
};

/**
 * @struct GeoAccuracy
 * @brief <B>Accuracy of the georeference; an unset value means unknown.</B>
 */
struct GeoAccuracy {
    std::optional<double> horizontal_m;     ///< horizontal accuracy in metres, >= 0
    std::optional<double> vertical_m;       ///< vertical accuracy in metres, >= 0
    std::optional<double> heading_deg;      ///< heading accuracy in degrees, >= 0
};

/**
 * @struct HeightConversion
 * @brief <B>Conversion of an original altitude into an ellipsoidal height: h = sourceValue_m + undulation_m.</B>
 */
struct HeightConversion {
    std::string sourceDatum;                                ///< e.g. "NGF-IGN69", "msl", or another national datum name
    GeoidModel geoidModel = GeoidModel::DEVICE_BUILTIN;     ///< geoid model giving the undulation
    double undulation_m = 0.0;                              ///< geoid undulation N in metres
    double sourceValue_m = 0.0;                             ///< original altitude in metres

    /**
     * @brief Boost serialization of the height conversion
     * @param[in,out] ar the archive to save to or load from
     * @param[in] version the version of the archive (unused)
     */
    template <typename Archive>
    void serialize(Archive &ar, const unsigned int /* version */)
    {
        ar & sourceDatum;
        ar & geoidModel;
        ar & undulation_m;
        ar & sourceValue_m;
    }
};

/**
 * @struct HeightReference
 * @brief <B>Reference of the height. The height type is always ellipsoidal WGS-84.</B>
 */
struct HeightReference {
    HeightSource source = HeightSource::UNKNOWN;    ///< where the height value came from
    std::optional<HeightConversion> conversion;     ///< how the height was converted; required for MAPS and BUILDING_PLANS, optional otherwise

    /**
     * @brief Boost serialization of the height reference
     * @param[in,out] ar the archive to save to or load from
     * @param[in] version the version of the archive (unused)
     */
    template <typename Archive>
    void serialize(Archive &ar, const unsigned int /* version */)
    {
        ar & source;
        // The optional conversion is stored as a presence flag, followed by the conversion if present
        if constexpr (Archive::is_saving::value) {
            bool hasConversion = conversion.has_value();
            ar & hasConversion;
            if (hasConversion) {
                ar & *conversion;
            }
        }
        else {
            bool hasConversion = false;
            ar & hasConversion;
            if (hasConversion) {
                conversion = HeightConversion();
                ar & *conversion;
            }
            else {
                conversion.reset();
            }
        }
    }
};

/**
 * @class GeoReference
 * @brief <B>Ties a map coordinate system to the Earth (WGS-84).</B>
 *
 * The map origin is located at the origin geopose position, and the origin geopose quaternion
 * rotates map-frame vectors into the local East-North-Up frame at that position ("map_to_enu").
 * The map is assumed to be metric (1 map unit = 1 metre).
 *
 * The JSON form (toJson / fromJson) follows the "georef" schema, version 1.
 */
class SOLARFRAMEWORK_API GeoReference {
public:
    /// @brief Current version of the georef schema
    static constexpr std::uint32_t SCHEMA_VERSION = 1;

    /// @brief Maximum allowed deviation of the origin quaternion norm from 1
    static constexpr double QUATERNION_NORM_TOLERANCE = 1e-6;
    
    /// @brief Maximum allowed difference in metres between h and sourceValue_m + undulation_m
    static constexpr double HEIGHT_CONVERSION_TOLERANCE_M = 0.001;

    /**
     * @brief GeoReference constructor. The creation time is set to now.
     * The method is UNSET: the georeference is not valid until setMethod is called
     */
    GeoReference();

    /**
     * @brief Create a validated georeference for a gravity-aligned map.
     * The creation time is set to now, the accuracy is unknown and the height source is UNKNOWN;
     * use the setters to fill them, then check the result again with isValid.
     * The map must be gravity-aligned (its up axis vertical): any tilt of the map is not represented
     * and turns into a position error growing with the distance to the origin.
     * @param[in] lat latitude of the map origin in degrees, in [-90, 90]
     * @param[in] lon longitude of the map origin in degrees, in [-180, 180]
     * @param[in] h height of the map origin in metres above the WGS-84 ellipsoid (not above sea level)
     * @param[out] error description of the first violated rule, empty on success
     * @param[in] upAxis which map axis points up
     * @param[in] headingDeg compass bearing of the map forward axis (see MapUpAxis), in degrees clockwise
     * from North: 0 = North, 90 = East
     * @param[in] method how the georeference was obtained (UNSET is rejected)
     * @param[in] sourceMapId the identifier of the source map: required for FROM_MAP, must be empty otherwise
     * @return the georeference, or std::nullopt if it is not valid (see isValid)
     */
    static std::optional<GeoReference> create(double lat, double lon, double h,
                                              std::string& error,
                                              MapUpAxis upAxis = MapUpAxis::MINUS_Y_UP,
                                              double headingDeg = 0.0,
                                              GeoReferenceMethod method = GeoReferenceMethod::MARKER_MEASURED,
                                              const std::string& sourceMapId = "");

    /**
     * @brief Create a validated georeference from any map orientation, including a tilted map.
     * The creation time is set to now, the accuracy is unknown and the height source is UNKNOWN;
     * use the setters to fill them, then check the result again with isValid.
     * @param[in] lat latitude of the map origin in degrees, in [-90, 90]
     * @param[in] lon longitude of the map origin in degrees, in [-180, 180]
     * @param[in] h height of the map origin in metres above the WGS-84 ellipsoid (not above sea level)
     * @param[out] error description of the first violated rule, empty on success
     * @param[in] mapToEnu rotation from the map frame to the local East-North-Up frame at the origin: it rotates
     * map-frame vectors into ENU (the identity means the map X, Y and Z axes point East, North and Up).
     * It is normalized; a zero or non-finite quaternion is rejected
     * @param[in] method how the georeference was obtained (UNSET is rejected)
     * @param[in] sourceMapId the identifier of the source map: required for FROM_MAP, must be empty otherwise
     * @return the georeference, or std::nullopt if it is not valid (see isValid)
     */
    static std::optional<GeoReference> create(double lat, double lon, double h,
                                              std::string& error,
                                              const Maths::Quaterniond& mapToEnu,
                                              GeoReferenceMethod method = GeoReferenceMethod::MARKER_MEASURED,
                                              const std::string& sourceMapId = "");

    /**
     * @brief GeoReference default destructor
     */
    ~GeoReference() = default;

    /**
     * @brief Get the version of the georef schema
     * @return the schema version
     */
    std::uint32_t getVersion() const { return m_version; }

    /**
     * @brief Get the geopose of the map origin
     * @return the origin geopose
     */
    const GeoPose& getOriginGeoPose() const { return m_originGeoPose; }

    /**
     * @brief Set the geopose of the map origin
     * @param[in] originGeoPose the origin position and the map_to_enu rotation (the quaternion is normalized)
     */
    void setOriginGeoPose(const GeoPose& originGeoPose);

    /**
     * @brief Get the method used to obtain the georeference
     * @return the method, UNSET if it has not been set yet
     */
    GeoReferenceMethod getMethod() const { return m_method; }

    /**
     * @brief Set the method used to obtain the georeference
     * @param[in] method the method
     * @param[in] sourceMapId the identifier of the source map: required for FROM_MAP, must be empty otherwise
     */
    void setMethod(GeoReferenceMethod method, const std::string& sourceMapId = "");

    /**
     * @brief Get the identifier of the map the georeference was inherited from
     * @return the source map identifier, empty unless the method is FROM_MAP
     */
    const std::string& getSourceMapId() const { return m_sourceMapId; }

    /**
     * @brief Get the accuracy of the georeference
     * @return the accuracy
     */
    const GeoAccuracy& getAccuracy() const { return m_accuracy; }

    /**
     * @brief Set the accuracy of the georeference
     * @param[in] accuracy the accuracy, with unset values for unknown ones
     */
    void setAccuracy(const GeoAccuracy& accuracy) { m_accuracy = accuracy; }

    /**
     * @brief Get the reference of the origin height
     * @return the height reference
     */
    const HeightReference& getHeightReference() const { return m_heightReference; }

    /**
     * @brief Set the reference of the origin height
     * @param[in] heightReference the height reference
     */
    void setHeightReference(const HeightReference& heightReference) { m_heightReference = heightReference; }

    /**
     * @brief Get the creation time of the georeference
     * @return the creation time, ISO 8601 in UTC ending in "Z"
     */
    const std::string& getCreatedTime() const { return m_createdTime; }

    /**
     * @brief Set the creation time of the georeference
     * @param[in] createdTime the creation time, ISO 8601 in UTC ending in "Z" (e.g. "2026-11-10T14:30:00Z")
     */
    void setCreatedTime(const std::string& createdTime) { m_createdTime = createdTime; }

    /**
     * @brief Get which map axis points up
     * @return the map axis that points up
     */
    MapUpAxis getMapUpAxis() const;

    /**
     * @brief Get compass bearing of the map forward axis (see MapUpAxis), in degrees clockwise
     * @return the compass bearing of the map forward axis
     */
    double getHeadingDeg() const;

    /**
     * @brief Check the georeference against the schema rules
     * @param[out] error description of the first violated rule, empty if valid
     * @return true if valid
     */
    bool isValid(std::string& error) const;

    /**
     * @brief Convert a point from the map frame to WGS-84
     * @param[in] mapPoint the point in the map frame, in metres
     * @return the WGS-84 position of the point
     */
    GeoPosition mapPointToGeodetic(const Vector3d& mapPoint) const;

    /**
     * @brief Convert a WGS-84 position to a point in the map frame
     * @param[in] position the WGS-84 position
     * @return the point in the map frame, in metres
     */
    Vector3d geodeticToMapPoint(const GeoPosition& position) const;

    /**
     * @brief Convert a pose in the map frame (e.g. a camera pose) to a geopose
     * @param[in] mapPose the pose in the map frame (pose frame to map frame)
     * @return the geopose, whose orientation is relative to the local East-North-Up frame at the pose position
     */
    GeoPose mapPoseToGeoPose(const Transform3Df& mapPose) const;

    /**
     * @brief Convert a geopose to a pose in the map frame (inverse of mapPoseToGeoPose)
     * @param[in] geoPose the geopose, whose orientation is relative to the local East-North-Up frame at its position
     * @return the pose in the map frame (pose frame to map frame), in metres
     */
    Transform3Df geoPoseToMapPose(const GeoPose& geoPose) const;

    /**
     * @brief Serialize to the "georef" JSON object
     * @return the JSON object
     */
    nlohmann::json toJson() const;

    /**
     * @brief Parse a "georef" JSON object and validate it
     * @param[in] json the JSON object
     * @param[out] error description of the first problem found, empty on success
     * @return the georeference, or std::nullopt if the object does not follow the schema
     */
    static std::optional<GeoReference> fromJson(const nlohmann::json& json, std::string& error);

    /**
     * @brief Get a human-readable description of the georeference
     * @return the description
     */
    std::string toString() const;

private:
    friend class boost::serialization::access;
    template <typename Archive>
    void serialize(Archive &ar, const unsigned int version);

    std::uint32_t       m_version = SCHEMA_VERSION;
    GeoPose             m_originGeoPose;
    GeoReferenceMethod  m_method = GeoReferenceMethod::UNSET;
    std::string         m_sourceMapId;      // only set when m_method is FROM_MAP
    GeoAccuracy         m_accuracy;
    HeightReference     m_heightReference;
    std::string         m_createdTime;
};

/**
 * @brief Convert a WGS-84 geodetic position to Earth-Centred Earth-Fixed coordinates
 * @param[in] position the WGS-84 position
 * @return the ECEF coordinates, in metres
 */
Vector3d geodeticToEcef(const GeoPosition& position);

/**
 * @brief Convert Earth-Centred Earth-Fixed coordinates to a WGS-84 geodetic position
 * @param[in] ecef the ECEF coordinates, in metres
 * @return the WGS-84 position
 */
GeoPosition ecefToGeodetic(const Vector3d& ecef);

/**
 * @brief Get the rotation from the local East-North-Up frame to Earth-Centred Earth-Fixed
 * @param[in] lat_deg latitude in degrees
 * @param[in] lon_deg longitude in degrees
 * @return the rotation, whose columns are the East, North and Up axes expressed in ECEF
 */
Maths::Matrix3d enuToEcefRotation(double lat_deg, double lon_deg);

/**
 * @brief Get the rotation from a gravity-aligned map frame to the local East-North-Up frame
 * @param[in] upAxis which map axis points up
 * @param[in] headingDeg compass bearing of the map forward axis (see MapUpAxis), in degrees clockwise from North
 * @return the map_to_enu rotation, whose columns are the map X, Y and Z axes expressed in ENU
 * @throws std::invalid_argument if upAxis is not a valid MapUpAxis
 */
Maths::Matrix3d mapToEnuRotation(MapUpAxis upAxis, double headingDeg);

/**
 * @brief Extracts the right and forward vectors (expressed in ENU) from the matrix, based on the map's "up" axis.
 * @param[in] r the map_to_enu rotation
 * @param[in] upAxis which map axis points up
 * @param[out] right the right vector
 * @param[out] forward the forward vector
 * @return the upAxis which map axis points up
 * @throws std::invalid_argument if upAxis is not a valid MapUpAxis
 */
void extractRightForward(const Maths::Matrix3d& r, MapUpAxis upAxis, Vector3d& right, Vector3d& forward);

/**
 * @brief Get the gravity-aligned map frame from a rotation
 * @param[in] r the map_to_enu rotation, whose columns are the map X, Y and Z axes expressed in ENU
 * @return the upAxis which map axis points up
 * @throws std::invalid_argument if the matrix is not compatible with any MapUpAxis
 */
MapUpAxis enuRotationToMapUpAxis(const Maths::Matrix3d& r);

/**
 * @brief Get the compass bearing of the map forward axis from a rotation
 * @param[in] r the map_to_enu rotation, whose columns are the map X, Y and Z axes expressed in ENU
 * @param[in] upAxis which map axis points up
 * @return the compass bearing of the map forward axis (see MapUpAxis), in degrees clockwise from North
 */
double enuRotationToHeadingDeg(const Maths::Matrix3d& r, MapUpAxis upAxis);

DECLARESERIALIZE(GeoReference);

}
}  // end of namespace SolAR

#endif // SOLAR_GEOREFERENCE_H
