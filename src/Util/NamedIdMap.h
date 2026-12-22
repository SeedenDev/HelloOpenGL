#pragma once
#include <cstdint>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

namespace Containers {
	template<typename T>
	class NamedIdMap {
	public:
		explicit NamedIdMap(const std::string& name): m_MapName(name) {
			m_Data.reserve(10);
			m_IdToIndex.reserve(10);
			m_NameToIndex.reserve(10);
			m_IdToIndex.reserve(10);
		}

		//TODO: add check for invalid id (id==0) and empty name parameter

		template<typename... Args>
		uint32_t Insert(const std::string& name, Args&&... args) {
			if(const auto it = m_NameToIndex.find(name); it != m_NameToIndex.end()) {
				std::cout << "Warning: tried to insert an object with the name " << name << " that is already present in the NamedIdMap " << m_MapName << std::endl;
				return m_IndexToId[it->second];
			}
			const size_t insertIndex = m_Data.size();
			const uint32_t id = ++m_NextId;
			m_Data.emplace_back(std::forward<Args>(args)...);
			m_IndexToId.push_back(id);
			m_NameToIndex[name] = insertIndex;
			m_IdToIndex[id] = insertIndex;
			return id;
		}

		T* Get(const uint32_t id) {
			if(const auto it = m_IdToIndex.find(id); it != m_IdToIndex.end()) return &m_Data[it->second];
			std::cout << "Warning: element not found on Get() with id " << id << " from NamedIdMap " << m_MapName << std::endl;
			return nullptr;
		}
		const T* Get(const uint32_t id) const { return (const T*) Get(id); }
		T* Get(const std::string& name) {
			if(const auto it = m_NameToIndex.find(name); it != m_NameToIndex.end()) return &m_Data[it->second];
			std::cout << "Warning: element not found on Get() with name " << name << " from NamedIdMap " << m_MapName << std::endl;
			return nullptr;
		}
		const T* Get(const std::string& name) const { return (const T*) Get(name); }
		uint32_t GetId(const std::string& name) const {
			if(const auto it = m_NameToIndex.find(name); it != m_NameToIndex.end()) return m_IndexToId[it->second];
			std::cout << "Warning: element not found on GetId(" << name << ") from NamedIdMap " << m_MapName << std::endl;
			return 0;
		}

		bool Contains(const uint32_t id) const { return m_IdToIndex.contains(id); }
		bool Contains(const std::string& name) const { return m_NameToIndex.contains(name); }

		//TODO(later): maybe merge somehow the lookup for loops...
		bool Remove(const uint32_t id) {
			const auto& result = m_IdToIndex.find(id);
			if(result==m_IdToIndex.end()) return false;
			const size_t index = result->second;
			// Prior to all, delete the [name,index] entry of the to-be-removed element
			for(auto it = m_NameToIndex.begin(); it!=m_NameToIndex.end(); ++it) {
				if(it->second==index) {
					m_NameToIndex.erase(it);
					break;
				}
			}
			// Swap the content of m_Data between the to-be-removed element and the last element (if needed)
			if(const size_t lastIndex = m_Data.size()-1; index!=lastIndex) {
				const uint32_t lastEltId = m_IndexToId[lastIndex];

				std::swap(m_Data[index], m_Data[lastIndex]);

				// Update the values for the swapped element
				for(const auto& [eltName, eltId] : m_NameToIndex) {
					if(eltId==lastIndex) {
						m_NameToIndex[eltName] = index;
						break;
					}
				}
				m_IndexToId[index]=lastEltId;
				m_IdToIndex[lastEltId]=index;
			}
			m_Data.pop_back();
			m_IndexToId.pop_back();
			m_IdToIndex.erase(id);
			return true;
		}
		bool Remove(const std::string& name) {
			const auto& it = m_NameToIndex.find(name);
			if(it==m_NameToIndex.end()) return false;
			return Remove(m_IndexToId[it->second]);
		}

		void Clear(const std::function<void(T)>& elementCallback) {
			for(T elt : m_Data) elementCallback(elt);
			m_Data.clear();
			m_IndexToId.clear();
			m_NameToIndex.clear();
			m_IdToIndex.clear();
			m_NextId = 0;
		}

		std::vector<T>::iterator begin() { return m_Data.begin(); }
		std::vector<T>::iterator end() { return m_Data.end(); }

	private:
		//TODO(Future): specific id for each resource type, to identify them by id (GetTypeById), perhaps (also useful when you don't want to give a name for runtime stuff)
		// and so T should be of a type that is a known resource (any asset, resource, data that is a "Type")
		// and i could do a T.SetId() and SetName() here, automatically
		// and it'd be so quick to remove element, no more for loop to find the name from the index or id, just Get(elementId).GetName()!

		const std::string m_MapName;
		uint32_t m_NextId = 0;
		//TODO: try to optimise this storage, idk if i can remove one map, the trade-off may be 2 vectors, idk if it'd be better imo (memory/speed)
		std::vector<T> m_Data; // Find an object with its index
		std::vector<uint32_t> m_IndexToId; // Object's index to its id
		std::unordered_map<std::string, size_t> m_NameToIndex; // Object's index to its name (set to allow search for a name, and eventually get the index with it too)
		std::unordered_map<uint32_t, size_t> m_IdToIndex; // Object's id to its index in the other containers
	};
}