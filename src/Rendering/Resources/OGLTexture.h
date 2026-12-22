#pragma once

class OpenGLTexture
{
private:
	unsigned int m_Handle = 0;
	int m_Width = 0, m_Height = 0;
	//TODO: add internal format, mipmap level count, etc..

public:
	OpenGLTexture(int width, int height, const unsigned char* data = nullptr);

	void Clean();
	void UploadData(const unsigned char* data) const;
	void Resize(int width, int height, const unsigned char* data = nullptr);

	int GetWidth() const { return m_Width; }
	int GetHeight() const { return m_Height; }
    unsigned int GetHandle() const { return m_Handle; }
};