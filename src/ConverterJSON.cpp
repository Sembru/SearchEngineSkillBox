#include <filesystem>
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <sstream>
#include <iomanip>

#include "ConverterJSON.h"

using json = nlohmann::json;

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    //Проверка существования файла config.json
    std::ifstream configFile ("config/config.json");
    if (!configFile.is_open())
    {
        throw std::runtime_error("config file is missing");
    }

    json config;
    configFile >> config;
    if(!config.contains("config"))
    {
        throw std::runtime_error(
            "config file is empty"
        );
    }

    //Вывод на экран название движка и проверка соответствия версии
    std::string name = config["config"]["name"];
    std::cout << "Starting " << name << std::endl;
    std::string version = config["config"]["version"];
    const std::string VERSION = "0.1";
    if (version != VERSION) {
        throw std::runtime_error("config.json has incorrect file version");
    }

    std::vector<std::string> documents;
    for (auto path : config["files"]) {

        std::filesystem::path filePath =
                std::filesystem::absolute(path.get<std::string>());

        std::ifstream file(filePath);

        if (!file.is_open()) {
            std::cerr << "file not found: "
                      << filePath
                      << std::endl;
            continue;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        documents.push_back(buffer.str());
    }
    return documents;
}

int ConverterJSON::GetResponsesLimit() {

    std::ifstream configFile ("config/config.json");

    if(!configFile.is_open())
    {
        throw std::runtime_error(
            "config file is missing"
        );
    }

    json config;
    configFile >> config;

    if (config["config"].contains("max_responses")) {
        return config["config"]["max_responses"];
    }
    return 5;
}

std::vector<std::string> ConverterJSON::GetRequests() {

    std::ifstream requestsFile ("config/requests.json");

    if(!requestsFile.is_open())
    {
        throw std::runtime_error(
            "requests file is missing"
        );
    }

    json requestsJson;
    requestsFile >> requestsJson;

    std::vector<std::string> requests;

    for (auto request : requestsJson["requests"]) {
        requests.push_back(request.get<std::string>());
    }
    return requests;
}

void ConverterJSON::putAnswers(const std::vector<std::vector<RelativeIndex>>& answers) {

    json result;
    result["answers"] = json::object();

    for (size_t i = 0; i < answers.size(); i++) {

        std::stringstream requestInd;
        requestInd << "request" << std::setw(3) << std::setfill('0') << i + 1;

        json requestJson;

        if (answers[i].empty()) {
            requestJson["result"] = false;
        } else {
            requestJson["result"] = true;

            json relevance = json::array();

            for (auto& item : answers[i]) {
                relevance.push_back({
                {"docid", item.doc_id},
                    {"rank", item.rank}
                    });
            }
            requestJson["relevance"] = relevance;
        }
        result["answers"][requestInd.str()] = requestJson;
    }
    std::ofstream outputFile ("config/answers.json");
    if (!outputFile.is_open()) {
        throw std::runtime_error("cannot create answers.json");
    }
    outputFile << std::setw(4) << result;
}