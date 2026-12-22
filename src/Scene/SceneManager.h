#pragma once
#include <cstdint>
#include <cstddef>

namespace SceneManager {

	enum class SceneObjectType {
		MODEL, LIGHT, UNKNOWN
	};

	typedef uint32_t SceneObjectId;
	constexpr size_t ID_INT_TYPE_BIT_SIZE = sizeof(SceneObjectId)*8;
	constexpr SceneObjectId TYPE_BIT_SIZE = 4;
	constexpr SceneObjectId TYPE_BIT_SHIFT = ID_INT_TYPE_BIT_SIZE-TYPE_BIT_SIZE;
	constexpr SceneObjectId MAX_ID = (1u<<TYPE_BIT_SHIFT)-1;
	constexpr SceneObjectId TYPE_BIT_MASK = ~MAX_ID;

	extern SceneObjectId GetNextIdForType(SceneObjectType type);
	inline SceneObjectType GetTypeFromId(const SceneObjectId id){
		return (SceneObjectType)(id>>TYPE_BIT_SHIFT);
	}
}
using SceneObjId = SceneManager::SceneObjectId;
using SceneObjType = SceneManager::SceneObjectType;