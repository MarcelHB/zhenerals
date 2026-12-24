// SPDX-Lichhnse-Identifier: GPL-2.0

#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

#include "RoadResolution.h"

namespace ZH {

// Top-left is 0, 0
RoadResolution::TextureCutsT RoadResolution::TEXTURE_CUTS = {{
    // straight (horizontal position)
    { {0.0f, 28.0f/T_SIZE}, {1.0f, 114.0f/T_SIZE} }
  , // broad curve (6 o'clock to 5 o'clock)
    { {3.0f/T_SIZE, 178.0f/T_SIZE}, {128.0f/T_SIZE, 134.0f/T_SIZE} }
  , // Y (downwards) junction
    { {164.0f/T_SIZE, 190.0f/T_SIZE}, {182.0f/T_SIZE, 128.0f/T_SIZE} }
  , // T junction (to right)
    { {368.0f/T_SIZE, 190.0f/T_SIZE}, {122.0f/T_SIZE, 130.0f/T_SIZE} }
  , // tight curve (6 o'clock to 5 o'clock)
    { {3.0f/T_SIZE, 336.0f/T_SIZE}, {63.0f/T_SIZE, 116.0f/T_SIZE} }
  , // joint (horizontal)
    { {99.0f/T_SIZE, 360.0f/T_SIZE}, {14.0f/T_SIZE, 128.0f/T_SIZE} }
  , // K junction (lower leg only to right)
    { {145.0f/T_SIZE, 332.0f/T_SIZE}, {196.0f/T_SIZE, 167.0f/T_SIZE} }
  , // cross
    { {360.0f/T_SIZE, 360.0f/T_SIZE}, {130.0f/T_SIZE, 130.0f/T_SIZE} }
}};

RoadResolution::RoadResolution(const Battlefield& battlefield) : battlefield(battlefield) {}

std::list<RoadResolution::RoadElement> RoadResolution::resolveRoadSystem(const Battlefield::RoadNode& node) const {
  std::list<RoadElement> roadElements;

  resetRoadSystem(node);
  resolveRoadSystem(node, roadElements, 1);

  return roadElements;
}

void RoadResolution::resetRoadSystem(const Battlefield::RoadNode& node) const {
  node.discovery = 0;

  for (auto& nodeRef : node.links) {
    auto& otherNode = nodeRef.get();
    if (otherNode.discovery != 0) {
      resetRoadSystem(otherNode);
    }
  }
}

void RoadResolution::resolveRoadSystem(
   const Battlefield::RoadNode& node
 , std::list<RoadElement>& elements
 , uint8_t discoveryValue
) const {
  node.discovery = discoveryValue;

  for (auto& nodeRef : node.links) {
    auto& otherNode = nodeRef.get();
    if (otherNode.discovery == 0) {
      resolveRoadSystem(nodeRef.get(), elements, discoveryValue + 1);
    } else if (otherNode.discovery < node.discovery) {
      auto& roadElement = elements.emplace_back();
      roadElement.roadType = node.type;
      roadElement.type = Battlefield::RoadNode::ElementType::STRAIGHT;

      float destDistOffset = 0.0f;
      float srcDistOffset = 0.0f;

      // crossings (130x130)
      if (otherNode.elementType == Battlefield::RoadNode::ElementType::CROSS) {
        destDistOffset = -65.0f;
      }
      if (node.elementType == Battlefield::RoadNode::ElementType::CROSS) {
        srcDistOffset = 65.0f;
      }

      // place center half-way between node locations
      auto thisLocation = node.location;
      thisLocation.y = battlefield.getWorldHeight(thisLocation);
      auto otherLocation = otherNode.location;
      otherLocation.y = battlefield.getWorldHeight(otherLocation);

      auto distVec = otherLocation - thisLocation;
      auto normDistVec = glm::normalize(distVec);

      thisLocation += normDistVec * (srcDistOffset / ROAD_STRETCH);
      otherLocation += normDistVec * (destDistOffset / ROAD_STRETCH);

      distVec = otherLocation - thisLocation;
      auto dist = glm::length(distVec);
      roadElement.location = thisLocation + (otherLocation - thisLocation) / 2.0f;
      roadElement.stretch = dist;
      roadElement.uStretch = (dist / T_SIZE) * ROAD_STRETCH;

      auto dotX = glm::dot(normDistVec, glm::vec3 {1.0f, 0.0f, 0.0f});
      auto dotZ = glm::dot(normDistVec, glm::vec3 {0.0f, 0.0f, 1.0f});

      if (dotX < 0.0f && dotZ < 0.0f || dotX > 0.0f && dotZ < 0.0f) {
        normDistVec *= -1.0f;
      }

      // rotation relative to X axis
      roadElement.floorRotation =
        -std::acos(
          glm::dot(normDistVec, glm::vec3 {1.0f, 0.0f, 0.0f})
        );

      if (node.elementType == Battlefield::RoadNode::ElementType::STRAIGHT) {
        if (thisLocation.y != otherLocation.y) {
          auto midSlope = (thisLocation + otherLocation) / 2.0f;

          auto toMidSlope = glm::translate(glm::mat4 {1.0f}, -midSlope);
          auto back = glm::translate(glm::mat4 {1.0f}, midSlope);

          auto axis = glm::cross(normDistVec, glm::vec3 {0.0f, 1.0f, 0.0f});
          float angle =
            std::atan2(normDistVec.y, std::sqrt(normDistVec.x * normDistVec.x + normDistVec.z * normDistVec.z));
          auto rotation = glm::rotate(glm::mat4 {1.0f}, angle, axis);

          roadElement.slopeRotation = back * rotation * toMidSlope;
        }
      }
    }
  }

  // Joint textures
  if (node.elementType == Battlefield::RoadNode::ElementType::CROSS) {
    auto thisLocation = node.location;
    thisLocation.y = battlefield.getWorldHeight(thisLocation);

    auto& roadElement = elements.emplace_back();
    roadElement.roadType = node.type;
    roadElement.type = node.elementType;
    roadElement.location = thisLocation;
    roadElement.uStretch = (130.0f / T_SIZE) * ROAD_STRETCH;
    roadElement.stretch = 130.0f / ROAD_STRETCH;
    roadElement.floorRotation = node.jointRotation;
    roadElement.zIndexOffset = 1;
  }
}

}
