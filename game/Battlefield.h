// SPDX-License-Identifier: GPL-2.0

#ifndef H_GAME_BATTLEFIELD
#define H_GAME_BATTLEFIELD

#include <list>

#include "common.h"
#include "Map.h"
#include "objects/InstanceFactory.h"
#include "gfx/Camera.h"

namespace ZH {

class Battlefield {
  public:
    class ScorchData {
      friend Battlefield;

      public:
        uint64_t id;
        glm::vec3 location;
        float radius = 1.0f;
        uint8_t type = 0;

      private:
        static uint64_t nextID;

        ScorchData();
    };

    struct RoadNode {
      enum class ElementType : uint8_t {
          STRAIGHT = 0
        , BROAD_CURVE
        , Y_JUNCTION
        , T_JUNCTION
        , TIGHT_CURVE
        , JOINT
        , K_JUNCTION
        , CROSS
      };

      uint32_t roadSystem = 0;
      glm::vec3 location;
      std::string type;
      ElementType elementType = ElementType::STRAIGHT;
      float jointRotation = 0.0f;
      BitField<Objects::Instance::InstanceFlag> flags;

      std::list<std::reference_wrapper<RoadNode>> links;
      mutable uint8_t discovery = 0;
    };

    Battlefield(
        std::shared_ptr<Map>
      , MapBuilder& mapBuilder
      , Objects::InstanceFactory& instanceFactory
    );

    bool cameraHasMoved() const;
    void frameDoneTick();

    const GFX::Camera& getCamera() const;
    Daytime getDaytime() const;
    std::shared_ptr<Map> getMap() const;
    const glm::vec2& getMapGameSize() const;
    std::list<std::shared_ptr<Objects::Instance>>& getObjectInstances();
    const std::list<RoadNode>& getRoads() const;
    const std::list<ScorchData>& getScorches() const;
    const glm::vec3 getSunlightNormal() const;
    float getWorldHeight(const glm::vec3&) const;
    glm::mat4 getWorldMatrix(const glm::vec3& pos, float radAngle) const;

    void moveCameraAxially(float x, float y);
    void moveCameraDirectionally(float x, float y);
    void setPerspectiveProjection(
        float near
      , float far
      , float fovDeg
      , float width
      , float height
    );
    void zoomCamera(float in);
  private:
    std::shared_ptr<Map> map;
    glm::vec2 mapGameSize;
    Objects::InstanceFactory& instanceFactory;
    GFX::Camera camera;
    bool newMatrices = true;
    glm::vec3 sunlightNormal;

    std::list<std::shared_ptr<Objects::Instance>> instances;
    std::list<RoadNode> roads;
    std::list<ScorchData> scorches;

    void floodRoad(RoadNode&, uint32_t);
    void loadInstances(MapBuilder& mapBuilder);
    void loadRoads(MapBuilder& mapBuilder);
    void loadScorches(MapBuilder& mapBuilder);
};

}

#endif
