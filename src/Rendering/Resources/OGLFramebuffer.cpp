#include "OGLFramebuffer.h"

#include <glad/glad.h>
#include <stdexcept>

OpenGLFramebuffer::OpenGLFramebuffer(const int width, const int height, const unsigned int msaaSampleCount)
    : m_Width(width), m_Height(height), m_MsaaSampleCount(msaaSampleCount) {

    // GL framebuffer setup (render-to-texture fb)
    glGenFramebuffers(1, &m_Fb);
    glBindFramebuffer(GL_FRAMEBUFFER, m_Fb);

    // Create a texture for the color attachment
    glGenTextures(1, &m_ColorAttachment);
    glActiveTexture(GL_TEXTURE30);//TODO: uhhhh what happens when there are multiple FBs? well i mean, uh fuck.
    if(m_MsaaSampleCount==0) {
    	glBindTexture(GL_TEXTURE_2D, m_ColorAttachment);
	    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL); // RGB or RGBA maybe RGBA8 doesn't work
    	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ColorAttachment, 0);
    }
	else {
    	glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, m_ColorAttachment);
		glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, m_MsaaSampleCount, GL_RGBA8, m_Width, m_Height, GL_TRUE);
		/*
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		 */
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, m_ColorAttachment, 0);
	}

	// Create a renderbuffer for the depth/stencil attachment
    /*
     * Note: for depth buffer and stencil buffer it is also possible to set a texture, and even ONE of 32bits for both (24bits depth buffer + 8bits stencil).
     * Attachment = GL_DEPTH/STENCIL_ATTACHMENT ; Component (for glTexImage internalformat(?) instead of RGBA8): GL_DEPTH_COMPONENT/GL_STENCIL_INDEX
     * Or for 2 in 1: glTexImage = GL_DEPTH24_STENCIL8 + GL_DEPTH_STENCIL + GL_UNSIGNED_INT_24_8
     * glFbTexture = GL_DEPTH_STENCIL_ATTACHMENT
     * Texture: if we want read/write. Renderbuffer if we don't need to read the samples = good for depth/stencil
     */
    glGenRenderbuffers(1, &m_DepthAttachment);
    glBindRenderbuffer(GL_RENDERBUFFER, m_DepthAttachment);
    if(m_MsaaSampleCount==0) glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_Width, m_Height);
	else glRenderbufferStorageMultisample(GL_RENDERBUFFER, m_MsaaSampleCount, GL_DEPTH24_STENCIL8, m_Width, m_Height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_DepthAttachment);

    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        throw std::runtime_error("Framebuffer is invalid. Aborting program.");
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void OpenGLFramebuffer::Bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, m_Fb);
    glViewport(0, 0, m_Width, m_Height);
}

void OpenGLFramebuffer::Clean(){
	glDeleteTextures(1, &m_ColorAttachment);
	glDeleteRenderbuffers(1, &m_DepthAttachment);
	glDeleteFramebuffers(1, &m_Fb);
	m_ColorAttachment = m_DepthAttachment = m_Fb = 0;
}

//TODO: does it rly work so easily, no draw call of the color attachment as a texture to the destination fb?
void OpenGLFramebuffer::BlitTo(const unsigned int destinationFb, const int destinationWidth, const int destinationHeight) const {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, m_Fb);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, destinationFb);
    glBlitFramebuffer(0, 0, m_Width, m_Height,
					  0, 0, destinationWidth, destinationHeight,
					   GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_STENCIL_BUFFER_BIT, GL_LINEAR); // or GL_NEAREST
}

void OpenGLFramebuffer::UpdateAttachments() const {
	glBindRenderbuffer(GL_RENDERBUFFER, m_DepthAttachment);
	glActiveTexture(GL_TEXTURE30);
	if(m_MsaaSampleCount==0) {
		glBindTexture(GL_TEXTURE_2D, m_ColorAttachment); // make sure the slot hasn't been changed (and eventually fuck up some rendering code bound to 30 TODO: FIX IT)
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
		glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_Width, m_Height);
	}
	else {
		glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, m_ColorAttachment);
		glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, m_MsaaSampleCount, GL_RGBA8, m_Width, m_Height, GL_TRUE);
		glRenderbufferStorageMultisample(GL_RENDERBUFFER, m_MsaaSampleCount, GL_DEPTH24_STENCIL8, m_Width, m_Height);
	}
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
}