/**
 * @copyright Copyright (c) 2022-2024 B-com http://www.b-com.com/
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

#ifndef SOLAR_MAPSMANAGER_H
#define SOLAR_MAPSMANAGER_H

#include "core/Messages.h"
#include "datastructure/Map.h"
#include "datastructure/GeoReference.h"
#include <xpcf/api/IComponentIntrospect.h>
#include <xpcf/api/IComponentManager.h>
#include <xpcf/core/helpers.h>

namespace SolAR {
namespace api {
namespace service {

///
/// @typedef GetMapRequestOption
/// @brief <B>Indicate if keyframe images must be kept or not in map datastructure</B>
///

enum class GetMapRequestOption {
    WITH_KEYFRAME_IMAGES = 0,
    WITHOUT_KEYFRAME_IMAGES = 1
};

///
/// @typedef MapProcessingType
/// @brief <B>Define the different types of map processing available</B>
///
enum class MapProcessingType {
    UNDEFINED = 0,
    RECTIFY_MAP = 1,
    DENSE_MAPPING = 2,
    GAUSSIAN_SPLATTING = 3,
    STRUCTURE_FROM_MOTION = 4,
    SEGMENTATION_2D = 5
};

/// @brief Return the text definition (string) of a MapProcessingType object
/// @param[in] mapProcessingType the map processing type
/// @return the text definition (string)
static std::string toString(const MapProcessingType mapProcessingType)
{
    std::string textDefinition = "";

    switch (mapProcessingType) {
        case MapProcessingType::UNDEFINED:
            textDefinition = "UNDEFINED";
            break;
        case MapProcessingType::RECTIFY_MAP:
            textDefinition = "RECTIFY_MAP";
            break;
        case MapProcessingType::DENSE_MAPPING:
            textDefinition = "DENSE_MAPPING";
            break;
        case MapProcessingType::GAUSSIAN_SPLATTING:
            textDefinition = "GAUSSIAN_SPLATTING";
            break;
        case MapProcessingType::STRUCTURE_FROM_MOTION:
            textDefinition = "STRUCTURE_FROM_MOTION";
            break;
        case MapProcessingType::SEGMENTATION_2D:
            textDefinition = "SEGMENTATION_2D";
            break;
        default:
            textDefinition = "Unknown value";
            break;
    }

    return textDefinition;
}

///
/// @typedef MapProcessingStatus
/// @brief <B>Indicate the status of a map processing</B>
///
enum class MapProcessingStatus {
    NO_PROCESSING = 0,    // No current processing for the map
    IN_PROGRESS = 1,      // Processing for the map still in progress
    FAILED = 2,           // Processing failed (and stopped) for the map
    COMPLETED = 3         // Processing completed and successful for the map
};

/// @brief Return the text definition (string) of a MapProcessingStatus object
/// @param[in] mapProcessingStatus the map processing status
/// @return the text definition (string)
static std::string toString(const MapProcessingStatus mapProcessingStatus)
{
    std::string textDefinition = "";

    switch (mapProcessingStatus) {
        case MapProcessingStatus::NO_PROCESSING:
            textDefinition = "NO_PROCESSING";
            break;
        case MapProcessingStatus::IN_PROGRESS:
            textDefinition = "IN_PROGRESS";
            break;
        case MapProcessingStatus::FAILED:
            textDefinition = "FAILED";
            break;
        case MapProcessingStatus::COMPLETED:
            textDefinition = "COMPLETED";
            break;
    default:
            textDefinition = "Unknown value";
            break;
    }

    return textDefinition;
}

///
/// @typedef MapExportImportFormat
/// @brief <B>Define the available formats for map export/import</B>
///
enum class MapExportImportFormat {
    UNDEFINED = 0,
    PLY_FORMAT = 1,
    COLMAP_FORMAT = 2
};

/// @brief Return the text definition (string) of a MapExportImportFormat object
/// @param[in] mapExportImportFormat the export format
/// @return the text definition (string)
static std::string toString(const MapExportImportFormat mapExportImportFormat)
{
    switch (mapExportImportFormat) {
        case MapExportImportFormat::UNDEFINED: return "UNDEFINED";
        case MapExportImportFormat::PLY_FORMAT: return "PLY_FORMAT";
        case MapExportImportFormat::COLMAP_FORMAT: return "COLMAP_FORMAT";
        default: throw std::invalid_argument("Map export/import format is unknown");
    }
}


/**
 * @class IMapsManager
 * @brief <B>Defines the maps manager interface.</B>
 * <TT>UUID: 3ae30e7d-9685-4860-8510-89fe98035a0f</TT>
 *
 * This class provides the interface to define a manager for all SolAR maps.
 */

class XPCF_CLIENTUUID("4863f2d1-023c-4095-8842-e6083e6ec54a") XPCF_SERVERUUID("2bc10e03-8a2d-44a1-b53e-d72d09f99b9b")
    XPCF_GRPC_CLIENT_RECV_SIZE("-1") XPCF_GRPC_CLIENT_SEND_SIZE("-1")
    IMapsManager : virtual public org::bcom::xpcf::IComponentIntrospect {
public:
    /// @brief IMapsManager default constructor
    IMapsManager() = default;

    /// @brief IMapsManager default destructor
    virtual ~IMapsManager() = default;

    /// @brief Create a new map which will be managed by the maps manager instance
    /// @param[in] mapUUID UUID of the map to create
    /// @return FrameworkReturnCode::_SUCCESS if the map is created, else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode createMap(const std::string & mapUUID) = 0;

    /// @brief Delete a map managed by the maps manager instance
    /// @param[in] mapUUID UUID of the map to delete
    /// @return FrameworkReturnCode::_SUCCESS if the map is deleted, else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode deleteMap(const std::string & mapUUID) = 0;

    /// @brief Get the list of all maps (UUID) managed by the maps manager instance
    /// @param[out] mapUUIDList list of UUID of all maps
    /// @return FrameworkReturnCode::_SUCCESS if the method succeeds, else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getAllMaps(std::vector<std::string> & mapUUIDList) const = 0;

    /// @brief Increase the number of clients using the map defined by its UUID
    /// @brief and return the URL of the MapUpdate service instance handling this map
    /// @param[in] mapUUID UUID of the map used by client
    /// @param[out] serviceURL URL of the MapUpdate service instance managing the map
    /// @return FrameworkReturnCode::_SUCCESS if a MapUpdate service URL is available, else
    ///         FrameworkReturnCode::_NO_SERVICE_REGISTERED if no MapUpdate service is registered
    ///         FrameworkReturnCode::_NO_SERVICE_AVAILABLE if no MapUpdate service is available
    ///         FrameworkReturnCode::_ERROR_ for other errors
    virtual FrameworkReturnCode increaseMapClients(const std::string & mapUUID, std::string & serviceURL) = 0;

    /// @brief Decrease the number of clients using the map defined by its UUID
    /// @param[in] mapUUID UUID of the map no more used by client
    /// @return FrameworkReturnCode::_SUCCESS if the method succeeds, else
    ///         FrameworkReturnCode::_NO_SERVICE_AVAILABLE if no MapUpdate service is handling the map
    ///         FrameworkReturnCode::_ERROR_ for other errors
    virtual FrameworkReturnCode decreaseMapClients(const std::string & mapUUID) = 0;

    /// @brief Request the map manager to get the datastructure of a specific map
    /// @param[in] mapUUID UUID of the map
    /// @param[out] map the output map datastructure
    /// @param[in] keyframeImagesOption indicate if the keyframe images are requested in output datastructure (requested by default)
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the map is available
    /// * FrameworkReturnCode::_UNKNOWN_MAP_UUID if mapUUID is unkown
    /// * FrameworkReturnCode::_NOT_FOUND if no datastructure files are found on storage
    /// * FrameworkReturnCode::_MAP_NO_DATA if the storage space dedicated to the map is empty (new map?)
    /// * FrameworkReturnCode::_MAP_MISSING_INFORMATION_FILE if information file is missing
    /// * FrameworkReturnCode::_MAP_UNSUPPORTED_VERSION if the map version is not compatible with the service version
    /// * FrameworkReturnCode::_MAP_UNSUPPORTED_DESCRIPTOR if the descriptor types are not compatible with the running services
    /// * else FrameworkReturnCode::_ERROR_
    [[grpc::client_receiveSize("-1")]] virtual FrameworkReturnCode getMapRequest(
        const std::string & mapUUID,
        SRef<SolAR::datastructure::Map> & map,
        const SolAR::api::service::GetMapRequestOption & keyframeImagesOption = SolAR::api::service::GetMapRequestOption::WITH_KEYFRAME_IMAGES) const = 0;

    /// @brief Request the map manager to update the datastructure of a specific map
    /// @param[in] mapUUID UUID of the map to use
    /// @param[in] mapDatastructure the input map datastructure
    /// @return FrameworkReturnCode::_SUCCESS if the data are ready to be processed, else FrameworkReturnCode::_ERROR_
    [[grpc::client_sendSize("-1")]] virtual FrameworkReturnCode setMapRequest(
        const std::string & mapUUID,
        const SRef<SolAR::datastructure::Map> mapDatastructure) = 0;

    /// @brief Request the map manager to get the point cloud of a map
    /// @param[in] mapUUID UUID of the map
    /// @param[out] pointCloud the output point cloud
    /// @return FrameworkReturnCode::_SUCCESS if the point cloud is available, else FrameworkReturnCode::_ERROR_
    [[grpc::client_receiveSize("-1")]] virtual FrameworkReturnCode getPointCloudRequest(
        const std::string & mapUUID,
        SRef<SolAR::datastructure::PointCloud> & pointCloud) const = 0;

    /// @brief Request the map manager for information on a specific map
    /// @param[in] mapUUID UUID of the map
    /// @param[out] version the version of the framework used to create the map
    /// @param[out] globalDescriptorType the global descriptor type used for the map
    /// @param[out] descriptorType the descriptor type used to extract descriptor for each keyframe
    /// @param[out] dataSize global size of the data structure of the map (in bytes)
    /// @param[out] areImageSaved true if images are saved with keyframes, false otherwise
    /// @param[out] mapProcessingHistory list of processing steps previously applied to the map
    /// @param[out] geoReference the georeference of the map, if exists
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the map information is available
    /// * FrameworkReturnCode::_UNKNOWN_MAP_UUID if mapUUID is unkown
    /// * FrameworkReturnCode::_NOT_FOUND if no datastructure files are found on storage
    /// * FrameworkReturnCode::_MAP_NO_DATA if the storage space dedicated to the map is empty (new map?)
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getMapInfo(const std::string & mapUUID,
                                           std::string & version,
                                           SolAR::datastructure::GlobalDescriptorType & globalDescriptorType,
                                           SolAR::datastructure::DescriptorType & descriptorType,
                                           uint32_t & dataSize,
                                           bool & areImageSaved,
                                           std::vector<SolAR::datastructure::MapProcessingStep> & mapProcessingHistory,
                                           SRef<SolAR::datastructure::GeoReference> & geoReference) const = 0;

    /// @brief Get data file contents for a specific map in a compressed buffer (ZIP format), to make a backup locally
    /// @param[in] mapUUID UUID of the map
    /// @param[out] compressedZipData the data structure files of the map in a compressed buffer (ZIP format)
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the map data is available
    /// * FrameworkReturnCode::_NOT_FOUND if mapUUID is not found on storage
    /// * FrameworkReturnCode::_MAP_NO_DATA if no data is available on storage for mapUUID
    /// * else FrameworkReturnCode::_ERROR_
    [[grpc::client_receiveSize("-1")]] virtual FrameworkReturnCode backupMap(
                                                    const std::string & mapUUID,
                                                    std::vector<unsigned char> & compressedZipData) const = 0;

    /// @brief Give data file contents for a specific map in a compressed buffer (ZIP format), to restore it on the remote server
    /// @param[in] mapUUID UUID of the map
    /// @param[in] compressedZipData the data structure files of the map in a compressed buffer (ZIP format)
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the map restoration was successful
    /// * else FrameworkReturnCode::_ERROR_
    [[grpc::client_sendSize("-1")]] virtual FrameworkReturnCode restoreMap(
                                                    const std::string & mapUUID,
                                                    const std::vector<unsigned char> & compressedZipData) = 0;

    /// @brief Return the list of available map processing types (i.e. available Map Processing services)
    /// @param[out] availableTypes list of available types
    /// @return FrameworkReturnCode::_SUCCESS if the method succeeds, else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getAvailableMapProcessingTypes(std::vector<MapProcessingType> & availableTypes) const = 0;


    /// @brief Extract images from a video (provided via its URL) asynchronously - for instance to be used in Structure from Motion processing
    ///        First, generate a new UUID for this set of images that then can be used to get extraction status
    ///        Then, start an asynchronous task to retrieve the video from its URL, save it locally,
    ///        extract images from this video and store them in a persistent and shared location
    ///        Finaly, delete the video file, which is no longer needed
    /// @param[in] videoURL the URL of the video
    /// @param[in] headers optional headers for the video request (a token for example)
    /// @param[out] imageUUID the UUID of the new set of images that will result from the extraction process
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if image extraction process is started
    /// * FrameworkReturnCode::_BUSY if an image extraction is alreday running
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode extractImagesFromVideo(const std::string & videoURL,
                                                       const std::string & headers,
                                                       std::string & imageUUID) = 0;

    /// @brief Get status and progress percentage concerning an image extraction from video
    /// @brief If status = COMPLETED then the image UUID can be used for a Structure From Motion processing
    /// @param[in] imageUUID the UUID of the set of images given by 'extractImagesFromVideo' method
    /// @param[out] status the current image extraction status
    /// @param[out] progress the current image extraction progress percentage (valid value should be between 0 and 1)
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the status and progress are available
    /// * FrameworkReturnCode::_NOT_FOUND if data is not available
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getExtractImagesFromVideoStatus(const std::string & imageUUID,
                                                                MapProcessingStatus & status,
                                                                float & progress) = 0;

    /// @brief Request for a map processing giving the type of process to apply (asynchronous)
    /// @param[in] mapOrImageUUID the UUID of the map or images (SfM) to process
    /// @param[in] resultMapUUID the UUID of the new map resulting from the processing
    /// @param[in] processingType the type of process to apply on the map
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if processing is able to proceed
    /// * FrameworkReturnCode::_NO_SERVICE_AVAILABLE if a necessary service is not available
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode requestMapProcessing(const std::string & mapOrImageUUID,
                                                     const std::string & resultMapUUID,
                                                     const MapProcessingType processingType) = 0;

    /// @brief Get status and progress percentage concerning a map processing in progress
    ///        If status = COMPLETED then give the map UUID of the new resulting map
    /// @param[in] resultMapUUID the UUID of the map resulting from the processing
    /// @param[out] status the current map processing status
    /// @param[out] processingType the current map processing type
    /// @param[out] progress the current progress percentage (valid value should be between 0 and 1)
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the status and progress are available
    /// * FrameworkReturnCode::_NOT_FOUND if data is not available
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getMapProcessingStatus(const std::string & resultMapUUID,
                                                       MapProcessingStatus & status,
                                                       MapProcessingType & processingType,
                                                       float & progress) = 0;

    /// @brief Provide the current data from a map processing for visualization
    /// (resulting from all map processing since the start of the pipeline)
    /// @param[in] resultMapUUID the UUID of the map resulting from the processing
    /// @param[out] pointCloud pipeline current point cloud
    /// @param[out] keyframePoses pipeline current keyframe poses
    /// * FrameworkReturnCode::_SUCCESS if data is available
    /// * FrameworkReturnCode::_NOT_FOUND if data is not available
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getMapProcessingData(const std::string & resultMapUUID,
                                                     std::vector<SRef<SolAR::datastructure::CloudPoint>> & pointCloud,
                                                     std::vector<SolAR::datastructure::Transform3Df> & keyframePoses) = 0;

    /// @brief Return the list of available map export/import formats (i.e. available Map Import Export services)
    /// @param[out] availableFormats list of available formats
    /// @return FrameworkReturnCode::_SUCCESS if the method succeeds, else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getAvailableMapExportImportFormats(std::vector<MapExportImportFormat> & availableFormats) const = 0;

    /// @brief Export the data structure of a map to a specific format
    /// @brief and return the result in a compressed buffer (ZIP format)
    /// @param[in] mapUUID UUID of the map
    /// @param[in] exportFormat the export format to apply
    /// @param[out] compressedZipExport the exported files of the map in a compressed buffer (ZIP format)
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the exported map data is available
    /// * FrameworkReturnCode::_NOT_FOUND if mapUUID is not found on storage
    /// * FrameworkReturnCode::_MAP_NO_DATA if no data is available on storage for mapUUID
    /// * FrameworkReturnCode::_NO_SERVICE_AVAILABLE if a necessary service is not available
    /// * else FrameworkReturnCode::_ERROR_
    [[grpc::client_receiveSize("-1")]] virtual FrameworkReturnCode exportMapToFormat(
        const std::string & mapUUID,
        const MapExportImportFormat & exportFormat,
        std::vector<unsigned char> & compressedZipExport) const = 0;

    /// @brief Import the data structure of a map in a specific format from a compressed buffer (ZIP format)
    /// @param[in] mapUUID UUID of the map
    /// @param[in] importFormat the import format to use
    /// @param[in] compressedZipImport the map imported files in a compressed buffer (ZIP format)
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the map has been successfully imported
    /// * FrameworkReturnCode::_NO_SERVICE_AVAILABLE if a necessary service is not available
    /// * else FrameworkReturnCode::_ERROR_
    [[grpc::client_sendSize("-1")]] virtual FrameworkReturnCode importMapFromFormat(
        const std::string & mapUUID,
        const MapExportImportFormat & importFormat,
        const std::vector<unsigned char> & compressedZipImport) const = 0;

    /// @brief Set the georeference for the given map
    /// @param[in] mapUUID UUID of the map to use
    /// @param[in] geoReference the georeference of the map
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the georeference has been set
    /// * FrameworkReturnCode::_UNKNOWN_MAP_UUID if mapUUID is unkown
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode setMapGeoReference(const std::string & mapUUID,
                                                   const SRef<SolAR::datastructure::GeoReference> & geoReference) = 0;

    /// @brief Get the georeference of the given map
    /// @param[in] mapUUID UUID of the map to use
    /// @param[out] geoReference the georeference of the map, if exists
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the georeference is available
    /// * FrameworkReturnCode::_UNKNOWN_MAP_UUID if mapUUID is unkown
    /// * FrameworkReturnCode::_MAP_NO_DATA if no georeference is available for the map
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode getMapGeoReference(const std::string & mapUUID,
                                                   SRef<SolAR::datastructure::GeoReference> & geoReference) const = 0;

    /// @brief Indicate if a map has a georeference
    /// @param[in] mapUUID UUID of the map to use
    /// @param[out] isGeoReferenced true if the map has a georeference, false otherwise
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the request succeeds
    /// * FrameworkReturnCode::_UNKNOWN_MAP_UUID if mapUUID is unkown
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode isMapGeoReferenced(const std::string & mapUUID,
                                                   bool & isGeoReferenced) const = 0;

    /// @brief Convert a pose in the map coordinate system (e.g. a keyframe pose) to a geopose using the given map georeference
    /// @param[in] mapUUID UUID of the map to use for the conversion (if georeferenced)
    /// @param[in] mapPose the pose in the map coordinate system
    /// @param[out] geoPose the geo-pose, whose orientation is relative to the local East-North-Up frame at the pose position
    /// @return
    /// * FrameworkReturnCode::_SUCCESS if the geo-pose is available
    /// * FrameworkReturnCode::_UNKNOWN_MAP_UUID if mapUUID is unkown
    /// * FrameworkReturnCode::_MAP_NO_DATA if the conversion is not possible (no georeference for the map)
    /// * else FrameworkReturnCode::_ERROR_
    virtual FrameworkReturnCode mapPoseToGeoPose(const std::string & mapUUID,
                                                 const SolAR::datastructure::Transform3Df & mapPose,
                                                 SolAR::datastructure::GeoPose & geoPose) const = 0;
};

} // service
} // api
} // SolAR

XPCF_DEFINE_INTERFACE_TRAITS(SolAR::api::service::IMapsManager,
                             "3ae30e7d-9685-4860-8510-89fe98035a0f",
                             "IMapsManager",
                             "The interface to define the maps manager")

#endif // SOLAR_MAPSMANAGER_H
