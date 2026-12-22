#include "SceneManager.h"

#include <atomic>
#include <cassert>

namespace SceneManager {
	static std::atomic<SceneObjectId> g_NextId{0};
	SceneObjectId GetNextIdForType(SceneObjectType type){
		assert(++g_NextId<MAX_ID);
		const SceneObjectId id = ((int64_t(type)<<TYPE_BIT_SHIFT) | (g_NextId & MAX_ID));
		assert(id!=0 && "Id is zero!");//Should never happen tbf
		return id;
	}
}