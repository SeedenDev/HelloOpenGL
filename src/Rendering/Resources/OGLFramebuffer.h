#pragma once

class OpenGLFramebuffer
{
private:
	unsigned int m_Fb = 0, m_ColorAttachment = 0, m_DepthAttachment = 0;
	int m_Width, m_Height;
	unsigned int m_MsaaSampleCount;

public:
	OpenGLFramebuffer(int width, int height, unsigned int msaaSampleCount=0);

	void Bind() const;
	void Clean();

	void BlitTo(unsigned int destinationFb, int destinationWidth, int destinationHeight) const;

	//Should only be called when resizing the RENDERING framebuffer, not the window. (e.g. render height/scale) TODO: a setting "MakeFBFitToWindow" in ImGui to resize when window is resized?
	void Resize(const int width, const int height){
		m_Width = width;
		m_Height = height;
		UpdateAttachments();
	}
	void SetMsaaLevel(const unsigned int msaaSampleCount){
		m_MsaaSampleCount = msaaSampleCount;
		//TODO: plan previous attachments deletion if it switches from no sample to having sample and vice versa
		UpdateAttachments();
	}

	int GetWidth() const { return m_Width; }
	int GetHeight() const { return m_Height; }

private:
	void UpdateAttachments() const;
};