#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>

struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

struct List {
    ListNode* head = nullptr;
    ListNode* tail = nullptr;
};

//загрузка из текстового файла
List LoadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open input file");
    }

    std::vector<ListNode*> nodes;
    std::vector<int> rand_indices;

    std::string line;

    while (std::getline(in, line)) {
        size_t sep = line.rfind(';');
        if (sep == std::string::npos) continue;

        std::string data = line.substr(0, sep);
        int rand_index = std::stoi(line.substr(sep + 1));

        ListNode* node = new ListNode();
        node->data = data;

        nodes.push_back(node);
        rand_indices.push_back(rand_index);
    }

    int n = nodes.size();

    // prev / next
    for (int i = 0; i < n; i++) {
        if (i > 0) nodes[i]->prev = nodes[i - 1];
        if (i < n - 1) nodes[i]->next = nodes[i + 1];
    }

    // rand
    for (int i = 0; i < n; i++) {
        if (rand_indices[i] != -1) {
            nodes[i]->rand = nodes[rand_indices[i]];
        }
    }

    List list;
    if (n > 0) {
        list.head = nodes[0];
        list.tail = nodes[n - 1];
    }

    return list;
}

//сериализация
void Serialize(const List& list, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot open output file");
    }

    std::vector<ListNode*> nodes;
    std::unordered_map<ListNode*, int> index_map;

    ListNode* curr = list.head;
    int index = 0;

    while (curr) {
        nodes.push_back(curr);
        index_map[curr] = index++;
        curr = curr->next;
    }

    int n = nodes.size();
    out.write((char*)&n, sizeof(n));

    for (int i = 0; i < n; i++) {
        ListNode* node = nodes[i];

        int len = node->data.size();
        out.write((char*)&len, sizeof(len));
        out.write(node->data.data(), len);

        int rand_index = node->rand ? index_map[node->rand] : -1;
        out.write((char*)&rand_index, sizeof(rand_index));
    }
}

//десериализация
List Deserialize(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open input file");
    }

    int n;
    in.read((char*)&n, sizeof(n));

    std::vector<ListNode*> nodes(n);
    std::vector<int> rand_indices(n);

    // создаём узлы
    for (int i = 0; i < n; i++) {
        nodes[i] = new ListNode();

        int len;
        in.read((char*)&len, sizeof(len));

        std::string data(len, '\0');
        in.read(data.data(), len);

        nodes[i]->data = data;

        in.read((char*)&rand_indices[i], sizeof(int));
    }

    // prev / next
    for (int i = 0; i < n; i++) {
        if (i > 0) nodes[i]->prev = nodes[i - 1];
        if (i < n - 1) nodes[i]->next = nodes[i + 1];
    }

    // rand
    for (int i = 0; i < n; i++) {
        if (rand_indices[i] != -1) {
            nodes[i]->rand = nodes[rand_indices[i]];
        }
    }

    List list;
    if (n > 0) {
        list.head = nodes[0];
        list.tail = nodes[n - 1];
    }

    return list;
}

//печать
void Print(const List& list) {
    ListNode* curr = list.head;
    int index = 0;

    while (curr) {
        std::cout << "Node " << index
                  << " data=" << curr->data;

        if (curr->rand)
            std::cout << " rand=" << curr->rand->data;
        else
            std::cout << " rand=null";

        std::cout << "\n";

        curr = curr->next;
        index++;
    }
}

//очистка памяти
void Free(List& list) {
    ListNode* curr = list.head;
    while (curr) {
        ListNode* next = curr->next;
        delete curr;
        curr = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
}

int main() {
    try {
        List list = LoadFromFile("inlet.in");

        Serialize(list, "outlet.out");

        List restored = Deserialize("outlet.out");

        std::cout << "Restored list:\n";
        Print(restored);

        Free(list);
        Free(restored);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}