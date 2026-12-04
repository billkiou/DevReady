#include <iostream>
#include <crow.h>
#include "repositories/CallRepository.h"
#include <stdexcept>


crow::json::wvalue callToJson(const Call& call)
{
    crow::json::wvalue response;

    response["id"] = std::to_string(call.id);
    response["direction"] = toString(call.direction);
    response["call_type"] = toString(call.calltype);
    response["from"] = call.from_number;
    response["to"] = call.to_number;
    response["duration"] = call.duration;
    response["is_archived"] = call.is_archived;
    response["created_at"] = call.created_at;
    response["notes"] = crow::json::wvalue::list();

    for (size_t i = 0; i < call.notes.size(); i++)
    {
        crow::json::wvalue noteJson;

        noteJson["id"] = std::to_string(call.notes[i].id);
        noteJson["call_id"] = std::to_string(call.notes[i].call_id);
        noteJson["content"] = call.notes[i].content;

        response["notes"][i] = std::move(noteJson);
    }

    return response;
}


crow::response jsonError(int statusCode, const std::string& message)
{
    crow::json::wvalue body;
    body["error"] = message;

    crow::response response(statusCode, body.dump());
    response.set_header("Content-Type", "application/json");

    return response;
}


int main()
{
    try {
    crow::SimpleApp app;

app.exception_handler([](crow::response& res) {
    res = jsonError(500, "Internal server error");
    res.end();
});


    CallRepository repository;

    CROW_ROUTE(app, "/calls") ([&repository]() {

        std::vector<Call> calls = repository.getAllCalls();

        crow::json::wvalue response;
        response["calls"] = crow::json::wvalue::list();

        for (size_t i = 0; i <calls.size(); i++)
        {
            crow::json::wvalue callJson;

            callJson["id"] = std::to_string(calls[i].id);
            callJson["direction"] = toString(calls[i].direction);
            callJson["call_type"] = toString(calls[i].calltype);
            callJson["from"] = calls[i].from_number;
            callJson["to"] = calls[i].to_number;
            callJson["duration"] = calls[i].duration;
            callJson["is_archived"] = calls[i].is_archived;
            callJson["created_at"] = calls[i].created_at;

            response["calls"][i] = std::move(callJson);
        }



        return response;
    });



    CROW_ROUTE(app, "/calls/<int>") ([&repository](int callid) {

    std::optional<Call> call = repository.getCallById(callid);

    if (!call.has_value())
    {
        return jsonError(404, "Call not found");
    }

    return crow::response(200, callToJson(*call));

    });


    CROW_ROUTE(app, "/calls/<int>/archive").methods(crow::HTTPMethod::PATCH)([&repository](int callid) {

    std::optional<Call> call = repository.archiveCall(callid);

        if (!call.has_value())
        {
            return jsonError(404, "Call not found");
        }

        return crow::response(200, callToJson(*call));

    });


    CROW_CATCHALL_ROUTE(app)([](crow::response& res) {
    if (res.code == 405)
    {
        res = jsonError(405, "Method not allowed");
    }
    else
    {
        res = jsonError(404, "Not found");
    }

    res.end();
    });


    app.port(18080).run();


    return 0;
    
    }
        catch (const std::exception& error)
    {
        std::cerr << "Application error: " << error.what() << std::endl;
        return 1;
    }
}