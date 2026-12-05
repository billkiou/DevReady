#include <iostream>
#include <curl/curl.h>
#include <stdexcept>
#include <cassert>
#include <nlohmann/json.hpp>
#include <string>

struct HttpResponse
{
    long statusCode;
    std::string body;
};


size_t writeCallback(char* data, size_t size, size_t count, void* response)
{
    size_t bytes = size * count;

    std::string* body = static_cast<std::string*>(response);

    body->append(data, bytes);

    return bytes;
}


HttpResponse sendRequest(const std::string& method, const std::string& endpoint)
{
    HttpResponse response{};

    CURL* curl = curl_easy_init();

    if (curl == nullptr)
    {
        throw std::runtime_error("Failed to initialize curl");
    }

    std::string url = "http://localhost:18080" + endpoint;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response.body);
    

    CURLcode result = curl_easy_perform(curl);

    if (result != CURLE_OK)
    {
        curl_easy_cleanup(curl);
        throw std::runtime_error("HTTP request failed");
    }

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response.statusCode);

    curl_easy_cleanup(curl);

    return response;
}


void testGetAllCalls()
{
    HttpResponse response = sendRequest("GET", "/calls");

    assert(response.statusCode == 200);

    nlohmann::json body = nlohmann::json::parse(response.body);

    assert(body.contains("calls"));
    assert(body["calls"].is_array());
    assert(!body["calls"].empty());

    for (const auto& call : body["calls"])
    {
        assert(call["is_archived"] == false);
    }

}


void testGetCallById()
{
    HttpResponse response = sendRequest("GET", "/calls/1");

    assert(response.statusCode == 200);

    nlohmann::json body = nlohmann::json::parse(response.body);

    assert(body["id"] == "1");
    assert(body.contains("notes"));
    assert(body["notes"].is_array());
    assert(!body["notes"].empty());

    for (const auto& note : body["notes"])
    {
        assert(note["call_id"] == body["id"]);
    }
}


void testGetNonExistentCall()
{
    HttpResponse response = sendRequest("GET", "/calls/999");

    assert(response.statusCode == 404);

    nlohmann::json body = nlohmann::json::parse(response.body);

    assert(body.contains("error"));
    assert(body["error"] == "Call not found");
}


void testArchiveCall()
{
    HttpResponse response = sendRequest("PATCH", "/calls/1/archive");

    assert(response.statusCode == 200);

    nlohmann::json body = nlohmann::json::parse(response.body);

    assert(body["id"] == "1");
    assert(body["is_archived"] == true);

    HttpResponse activeCalls = sendRequest("GET", "/calls");

    assert(activeCalls.statusCode == 200);

    nlohmann::json activeBody = nlohmann::json::parse(activeCalls.body);

    for (const auto& call : activeBody.at("calls"))
    {
        assert(call["id"] != "1");
    }

}


void testArchiveNonExistentCall()
{
    HttpResponse response = sendRequest("PATCH", "/calls/999/archive");

    assert(response.statusCode == 404);

    nlohmann::json body = nlohmann::json::parse(response.body);

    assert(body.contains("error"));
    assert(body["error"] == "Call not found");
}


void testInvalidEndpoint()
{
    HttpResponse response = sendRequest("GET", "/invalid");

    assert(response.statusCode == 404);

    nlohmann::json body = nlohmann::json::parse(response.body);

    assert(body.contains("error"));
    assert(body["error"] == "Not found");
}


void testMethodNotAllowed()
{
    HttpResponse response = sendRequest("POST", "/calls");

    assert(response.statusCode == 405);

    nlohmann::json body = nlohmann::json::parse(response.body);

    assert(body.contains("error"));
    assert(body["error"] == "Method not allowed");
}


int main()
{
    testGetAllCalls();
    testGetCallById();
    testGetNonExistentCall();
    testArchiveCall();
    testArchiveNonExistentCall();
    testInvalidEndpoint();
    testMethodNotAllowed();

    std::cout << "All API tests passed!" << std::endl;

    return 0;
}