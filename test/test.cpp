#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

#include <regex>
#include <algorithm>
#include <vector>
#include <map>

struct position { double x, y, z; };
struct quaternion { double w, x, y, z; };
struct pose {
    position coords;
    quaternion orientation;
};

using positionList = std::vector<position>;
using quaternionList = std::vector<quaternion>;

std::vector<int> getCheckpointIDs(std::string &payload){
    std::vector<int> checkpointIDs;

    // Using regex, we extract the values we need in an interable form
    const std::regex id_regex("\\\"checkpoint_id\\\"\\s*:\\s*(-?[0-9]+)"); 
    std::sregex_iterator it(payload.begin(), payload.end(), id_regex);
    std::sregex_iterator end;

    for (; it != end; ++it){
        const std::smatch& m = *it;
        checkpointIDs.push_back(std::stoi(m[1]));
    }

    return checkpointIDs;
}

positionList getPositions(std::string &payload){
    positionList targetPositions;

    const std::regex position_regex("\\\"position\\\"\\s*:\\s*\\[\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)");
    std::sregex_iterator it(payload.begin(), payload.end(), position_regex);
    std::sregex_iterator end;

    for (; it != end; ++it){
        position currentTargetPos;

        currentTargetPos.x = std::stod((*it)[1]);
        currentTargetPos.y = std::stod((*it)[2]);
        currentTargetPos.z = std::stod((*it)[3]);

        targetPositions.push_back(currentTargetPos);
    }

    return targetPositions;
}

quaternionList getQuaternions(std::string &payload){
    quaternionList quaternions;

    const std::regex position_regex("\\\"quaternion\\\"\\s*:\\s*\\[\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*");
    std::sregex_iterator it(payload.begin(), payload.end(), position_regex);
    std::sregex_iterator end;

    for (; it != end; ++it){
        quaternion currentTargetQuat;

        currentTargetQuat.w = std::stod((*it)[1]);
        currentTargetQuat.x = std::stod((*it)[2]);
        currentTargetQuat.y = std::stod((*it)[3]);
        currentTargetQuat.z = std::stod((*it)[4]);

        quaternions.push_back(currentTargetQuat);
    }

    return quaternions;
}

std::map<int, pose> checkpointPositions(std::vector<int> &vectorIDs, positionList &positions, quaternionList &quaternions){
    std::map <int, pose> poses;

    for (int i = 0; i < vectorIDs.size(); i++){
        int positionIdx = i * 2; // because each list has 2 elements per item in each list
        int quaternionIdx = positionIdx + 1; // skips over to odd numbers since we want the one in the "attitude"

        pose currentPose;
        currentPose.coords = positions[positionIdx];
        currentPose.orientation = quaternions[quaternionIdx];

        poses[vectorIDs[i]] = currentPose;
    }

    return poses;
}

std::map<int, pose> markerPositions(std::vector<int> & vectorIDs, positionList &positions, quaternionList &quaternions){
    std::map <int, pose> poses;

    for (int i = 0; i < vectorIDs.size(); i++){
        int quaternionIdx = i * 2; // gets the quats in even indices since those are inside "marker_pose"
        int positionIdx = quaternionIdx + 1; // skip over to odd indices since we want the one in "marker_pose"

        pose currentPose;
        currentPose.coords = positions[positionIdx];
        currentPose.orientation = quaternions[quaternionIdx];

        poses[vectorIDs[i]] = currentPose;
    }

    return poses;
}

int main() {
    std::ifstream file("cheat_sheet.json");
    if (!file.is_open()) {
        std::cerr << "Could not open the file!\n";
        return 1;
    }

    // Stream the file buffer directly into a stringstream
    std::stringstream buffer;
    buffer << file.rdbuf();
    
    std::string payload = buffer.str();

    std::replace(payload.begin(), payload.end(), '\n', ' '); // Turns the string into a one-liner

    std::vector<int> vectorIDs = getCheckpointIDs(payload); // Get the checkpoint IDs
    positionList positions = getPositions(payload); // Get position data
    quaternionList quaternions = getQuaternions(payload); // Get quaternion data

    std::map<int, pose> checkpointData = checkpointPositions(vectorIDs, positions, quaternions);
    std::map<int, pose> markerData = markerPositions(vectorIDs, positions, quaternions); 

    int search_id = vectorIDs[1];

    std::cout << "Checkpoint ID: " << search_id << "\n";
    std::cout << "Checkpoint Position: " << checkpointData[search_id].coords.x << ", " << checkpointData[search_id].coords.y << ", " << checkpointData[search_id].coords.z << "\n";
    std::cout << "Checkpoint Quaternion: " << checkpointData[search_id].orientation.w << ", " << checkpointData[search_id].orientation.x << ", " << checkpointData[search_id].orientation.y << ", " << checkpointData[search_id].orientation.z << "\n";
    std::cout << "Marker Position: " << markerData[search_id].coords.x << ", " << markerData[search_id].coords.y << ", " << markerData[search_id].coords.z << "\n";
    std::cout << "Marker Quaternion: " << markerData[search_id].orientation.w << ", " << markerData[search_id].orientation.x << ", " << markerData[search_id].orientation.y << ", " << markerData[search_id].orientation.z << "\n";
    return 0;
}