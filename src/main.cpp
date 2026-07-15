#include <iostream>

#include "ConverterJSON.h"
#include "InvertedIndex.h"
#include "SearchServer.h"


int main()
{

    try
    {

        ConverterJSON converter;

        InvertedIndex index;

        auto docs = converter.GetTextDocuments();

        index.UpdateDocumentBase(docs);

        SearchServer searchServer(index);

        auto requests = converter.GetRequests();

        int maxResponse = converter.GetResponsesLimit();

        auto answers = searchServer.search(requests, maxResponse);

        converter.putAnswers(answers);

        std::cout << "Search engine finished successfully\n";

    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}