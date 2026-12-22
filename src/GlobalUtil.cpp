#include "GlobalUtil.h"

#include <curl/curl.h>
#include <curl/easy.h>
#include <glm/ext/matrix_transform.hpp>

glm::mat4 MathUtil::ComputeModelMatrix(const Geometry::Transform3D& transform)
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, transform.position);
    //TODO: Rotations are euler angles for now so gimble lock + not sure about the tri-rotation
    model = glm::rotate(model, glm::radians(transform.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(transform.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(transform.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, transform.scale);
    return model;
}

static CURL* s_Curl = curl_easy_init(); // global init TODO: curl_easy_cleanup(s_Curl); + curl_global_cleanup(); at the end of the program?
static size_t WriteToStringCallback(void* ptr, size_t size, size_t count, std::string* data)
{
    data->append((char*)ptr, size * count);
    return size * count;
}
std::string Curl::GetRemoteData(const std::string& url)
{
    std::string data;
    if (s_Curl) {
        curl_easy_setopt(s_Curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(s_Curl, CURLOPT_SSL_VERIFYPEER, 0);
        curl_easy_setopt(s_Curl, CURLOPT_SSL_VERIFYHOST, 0);
        curl_easy_setopt(s_Curl, CURLOPT_WRITEFUNCTION, WriteToStringCallback);
        curl_easy_setopt(s_Curl, CURLOPT_WRITEDATA, &data);
        const CURLcode result = curl_easy_perform(s_Curl);
        if (result != CURLE_OK)
            printf("error: %s\n", curl_easy_strerror(result));
        // curl_easy_cleanup(s_Curl);
    }
    // curl_global_cleanup();
    return data;
}