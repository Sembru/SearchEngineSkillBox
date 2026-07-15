#include "SearchServer.h"

#include <algorithm>
#include <map>
#include <set>
#include <sstream>
#include <vector>

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input, int maxResponses)
{
    std::vector<std::vector<RelativeIndex>> result;

    for (const auto& query : queries_input)
    {
        std::stringstream ss(query);
        std::string word;

        // Собираем уникальные слова запроса
        std::set<std::string> unique_set;
        while (ss >> word)
        {
            unique_set.insert(word);
        }

        std::vector<std::string> words(unique_set.begin(), unique_set.end());

        // Сортируем слова по редкости (по количеству документов)
        std::sort(words.begin(), words.end(),
                  [this](const std::string& lhs, const std::string& rhs)
                  {
                      return _index.GetWordCount(lhs).size() <
                             _index.GetWordCount(rhs).size();
                  });

        std::map<size_t, size_t> absolute_relevance;
        bool first_word = true;

        // Находим документы, содержащие все слова запроса
        for (const auto& current_word : words)
        {
            auto entries = _index.GetWordCount(current_word);

            if (entries.empty())
            {
                absolute_relevance.clear();
                break;
            }

            std::map<size_t, size_t> current_docs;

            for (const auto& entry : entries)
            {
                current_docs[entry.doc_id] = entry.count;
            }

            if (first_word)
            {
                absolute_relevance = current_docs;
                first_word = false;
            }
            else
            {
                std::map<size_t, size_t> intersection;

                for (const auto& [doc_id, rank] : absolute_relevance)
                {
                    auto it = current_docs.find(doc_id);

                    if (it != current_docs.end())
                    {
                        intersection[doc_id] = rank + it->second;
                    }
                }

                absolute_relevance = std::move(intersection);
            }

            if (absolute_relevance.empty())
                break;
        }

        std::vector<RelativeIndex> current_result;

        if (!absolute_relevance.empty())
        {
            size_t max_rank = 0;

            for (const auto& [doc_id, rank] : absolute_relevance)
            {
                if (rank > max_rank)
                    max_rank = rank;
            }

            for (const auto& [doc_id, rank] : absolute_relevance)
            {
                current_result.push_back(
                {
                    doc_id,
                    static_cast<float>(rank) / static_cast<float>(max_rank)
                });
            }

            std::sort(current_result.begin(),
                      current_result.end(),
                      [](const RelativeIndex& lhs,
                         const RelativeIndex& rhs)
                      {
                          if (lhs.rank != rhs.rank)
                              return lhs.rank > rhs.rank;

                          return lhs.doc_id < rhs.doc_id;
                      });
            if (current_result.size() > static_cast<size_t>(maxResponses)) {
                current_result.resize(maxResponses);
            }
        }

        result.push_back(std::move(current_result));
    }

    return result;
}