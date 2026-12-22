#pragma once
#include <string>

#include "Asset/AssetsManager.h"

namespace Assets {


	class Shader {
	public:
		explicit Shader(const std::string& fileName): m_FileName(fileName){}

		const std::string& GetFileName() const { return m_FileName; }

	private:
		const std::string m_FileName;

	};
}