#include "OGLTexture.h"

#include <glad/glad.h>

#include "GLUtil.h"

OpenGLTexture::OpenGLTexture(const int width, const int height, const unsigned char* data)
	: m_Width(width), m_Height(height) {
	glGenTextures(1, &m_Handle);
	glActiveTexture(GL_TEXTURE0);//TODO: fix this shit everywhere in the code, it is bad + a major critical issue when multi-threading will be added (perhaps not in this project)
	const int lastHandle = GLUtil::GetHandleAtActiveTextureSlot();
	glBindTexture(GL_TEXTURE_2D, m_Handle);

	//TODO: add parameters to choose those options (like SetFilter/Wrap etc)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST); // GL_NEAREST ; GL_NEAREST_MIPMAP_NEAREST ; GL_NEAREST_MIPMAP_LINEAR
	// ; GL_LINEAR ; GL_LINEAR_MIPMAP_LINEAR ; GL_LINEAR_MIPMAP_NEAREST
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // only GL_NEAREST or GL_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // GL_REPEAT ; GL_MIRRORED_REPEAT ; GL_CLAMP_TO_EDGE
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data ? data : NULL);
	glGenerateMipmap(GL_TEXTURE_2D);

	glBindTexture(GL_TEXTURE_2D, lastHandle);
}

void OpenGLTexture::Clean(){
	glDeleteTextures(1, &m_Handle);
	m_Handle = 0;
}

void OpenGLTexture::UploadData(const unsigned char* data) const {
	if(!data) {
		std::cerr << "Trying to upload empty data to a 2D Texture"; //TODO: would be cool to add some sort of ID
		return;
	}
	glActiveTexture(GL_TEXTURE0);
	const int lastHandle = GLUtil::GetHandleAtActiveTextureSlot();
	glBindTexture(GL_TEXTURE_2D, m_Handle);
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_Width, m_Height, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, lastHandle);
}

void OpenGLTexture::Resize(const int width, const int height, const unsigned char* data) {
	m_Width = width;
	m_Height = height;
	glActiveTexture(GL_TEXTURE0);
	const int lastHandle = GLUtil::GetHandleAtActiveTextureSlot();
	glBindTexture(GL_TEXTURE_2D, m_Handle);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data ? data : NULL);
	glGenerateMipmap(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, lastHandle);
}
