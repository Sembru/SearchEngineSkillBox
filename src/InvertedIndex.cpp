#include "InvertedIndex.h"

#include <map>
#include <string>
#include <vector>
#include <sstream>
#include <utility>
#include <thread>
#include <algorithm>
#include <mutex>

void InvertedIndex::UpdateDocumentBase(const std::vector<std::string>& input_docs) {
    docs = std::move(input_docs);

    freq_dictionary.clear();

    std::vector<std::thread> threads;


    for (size_t i = 0; i < docs.size(); ++i) {
        threads.emplace_back(&InvertedIndex::IndexDocument,this, i);
    }

    for (auto& t : threads) {
        t.join();
    }

    for (auto& item : freq_dictionary) {
        std::sort(item.second.begin(), item.second.end(),
        [](const Entry& a, const Entry& b) {
            return a.doc_id < b.doc_id;
        }
        );
    }
}

void InvertedIndex::IndexDocument(size_t doc_id) {
    std::stringstream ss(docs[doc_id]);

    std::string word;

    std::map<std::string, size_t> word_count;

    while (ss >> word) {
        word_count[word]++;
    }

    std::lock_guard<std::mutex> lock(mutex_index);

    for (auto& [w, count] : word_count) {
        freq_dictionary[w].push_back({doc_id, count});
    }
}

std::vector<Entry> InvertedIndex::GetWordCount(const std::string &word) {
    auto it = freq_dictionary.find(word);
    if (it != freq_dictionary.end()) {
        return it->second;
}

return {};

}