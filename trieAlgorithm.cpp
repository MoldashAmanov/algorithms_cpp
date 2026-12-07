#include <iostream>
#include <string>
#include <vector>
#include <memory>

class TrieNode
{
    public:
        std::vector<std::unique_ptr<TrieNode>> children;
        bool is_end_of_word;
        TrieNode() : children(26), is_end_of_word(false) {}
};

class Trie
{
    std::unique_ptr<TrieNode> root;

    public:
        Trie() : root(std::make_unique<TrieNode>()) {}

        void insert(const std::string& word)
        {
            TrieNode* node = root.get();
            for (char c : word)
            {
                int idx = c - 'a';
                if (!node->children[idx])
                    node->children[idx] = std::make_unique<TrieNode>();
                node = node->children[idx].get();
            }
            node->is_end_of_word = true;
        }

        bool search(const std::string& word)
        {
            TrieNode* node = root.get();
            for (char c : word)
            {
                int idx = c - 'a';
                if (!node->children[idx])
                    return false;
                node = node->children[idx].get();
            }
            return node->is_end_of_word;
        }
};

int main()
{
    Trie trie;

    std::vector<std::string> words = {"apple", "app", "apply", "ape", "bat", "bath", "banana"};
    for (const auto& w : words)
        trie.insert(w);

    std::cout << "=== search ===\n";
    for (const auto& w : {"apple", "app", "appl", "banana", "cat", "bat", "bath"})
        std::cout << "  search(\"" << w << "\") = "
                << (trie.search(w) ? "true" : "false") << "\n";

    return 0; 
}