#pragma once
#include  <string>
#include  <vector>
#include "RelativeIndex.h"
//Класс для работы с JSON-files

class ConverterJSON
{
public:
    ConverterJSON() = default;

    std::vector<std::string> GetTextDocuments();

    int GetResponsesLimit();

    std::vector<std::string> GetRequests();

    void putAnswers(const std::vector<std::vector<RelativeIndex>>& answers);
};
