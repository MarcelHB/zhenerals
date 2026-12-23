// SPDX-License-Identifier: GPL-2.0

#include <array>
#include <vector>

#include <glm/glm.hpp>

#include "Battlefield.h"

namespace ZH {

class RoadResolution {
  public:
    using TextureCutsT =
      const std::vector<
        // position, size, as UV coord
        std::pair<const glm::vec2, const glm::vec2>
      >;

    struct RoadElement {
      Battlefield::RoadNode::ElementType type;
      glm::vec3 location;
      // the INI ref
      std::string roadType;
      // helper against z-fighting until there is a seamless positioning
      uint8_t zIndexOffset = 0;

      float floorRotation = 0.0f;
      glm::vec3 slopeRotationAxis;
      float slopeRotation = 0.0f;

      // for straight street in length direction
      float stretch = 1.0f;
      // 1.0f = full texture length on U axis
      float uStretch = 1.0f;
      // where to start UV-wise in length direction
      float offset = 0.0f;

      // corners: what vertices need to be prolonged by the texture width
      uint8_t toothBits = 0;
    };

    static constexpr float T_SIZE = 512.0f;
    static constexpr float ROAD_STRETCH = 3.85f; // Mapping between textures and world coordinates?
    static const TextureCutsT TEXTURE_CUTS;

    RoadResolution(const Battlefield&);

    std::list<RoadElement> resolveRoadSystem(const Battlefield::RoadNode&) const;
  private:
    const Battlefield& battlefield;

    void resetRoadSystem(const Battlefield::RoadNode&) const;
    void resolveRoadSystem(
        const Battlefield::RoadNode&
      , std::list<RoadElement>&
      , uint8_t
    ) const;
};

}
