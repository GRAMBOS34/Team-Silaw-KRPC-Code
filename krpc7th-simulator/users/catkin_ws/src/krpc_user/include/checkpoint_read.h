#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

#include <regex>
#include <vector>
#include <map>

// CPR = Checkpoint Read
namespace cpr{
    struct position { double x, y, z; };
    struct quaternion { double x, y, z, w; };
    struct pose {
        position coords;
        quaternion orientation;
    };

    using positionList = std::vector<position>;
    using quaternionList = std::vector<quaternion>;

    std::vector<int> getCheckpointIDs(std::string &payload);
    positionList getPositions(std::string &payload);
    quaternionList getQuaternions(std::string &payload);
    std::map<int, pose> checkpointPositions(
        std::vector<int> &vectorIDs, 
        positionList &positions, 
        quaternionList &quaternions);

    std::map<int, pose> markerPositions(
        std::vector<int> &vectorIDs, 
        positionList &positions, 
        quaternionList &quaternions);
}

// TODO: Add a way to read the bands (score_bands, centering_bands, and roll_bands)