#include "symbol_info.h"
#include <vector>
#include <list>
#include <string>
#include <fstream>
#include <iostream>
using namespace std;

class scope_table {
private:
    int bucket_count;
    int unique_id;
    scope_table* parent_scope;
    vector<list<symbol_info*>> table;

    int hash_function(const string& name) {
        int hash = 0;
        for (char c : name) {
            hash += c;
        }
        return hash % bucket_count;
    }

public:
    scope_table() = default;

    scope_table(int bucket_count, int unique_id, scope_table* parent_scope) {
        this->bucket_count = bucket_count;
        this->unique_id = unique_id;
        this->parent_scope = parent_scope;
        table.resize(bucket_count);
    }

    ~scope_table() {
        for (int i = 0; i < bucket_count; ++i) {
            for (symbol_info* symbol : table[i]) {
                delete symbol;
            }
        }
    }

    

    scope_table* get_parent_scope() {
        return parent_scope;
    }

    int get_unique_id() {
        return unique_id;
    }

    // table e particular kono value ache kina check korbo
    symbol_info* lookup_in_scope(symbol_info* symbol) {
        int index = hash_function(symbol->getname());
        for (symbol_info* symbl : table[index]) {
            if (symbl->getname() == symbol->getname()) {
                return symbl;
            }
        }
        return nullptr;
    }

    // scope table e kichu ekta insert kora 
    bool insert_in_scope(symbol_info* symbol) {
        if (lookup_in_scope(symbol) != nullptr) {
            return false;  // Already exists
        }
        int index = hash_function(symbol->getname());
        table[index].push_back(symbol);
        return true;
    }

    // kono value ke scope table theke delete korte chaile 
    bool delete_from_scope(symbol_info* symbol) {
        int index = hash_function(symbol->getname());
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if ((*it)->getname() == symbol->getname()) {
                delete *it;
                table[index].erase(it);
                return true;
            }
        }
        return false;
    }

    // multiple scope print kora 
    void print_scope_table(ofstream& outlog) {
        outlog << "ScopeTable # " << unique_id << endl;
        
        for (int i = 0; i < bucket_count; ++i) {
            if (!table[i].empty()) {
                outlog << i << " --> \n";
                for (symbol_info* entry : table[i]) {
                    outlog << "< " << entry->getname() << " : " << entry->get_type() << " >\n";
    
                    string sym_type = entry->get_symbol_type();

                    if (sym_type == "Variable") {
                        outlog << "Variable\n";
                        outlog << "Type: " << entry->get_return_type() << "\n";
                    }
 
                    else if (sym_type == "Function") {
                        outlog << "Function Definition\n";
                        outlog << "Return Type: " << entry->get_return_type() << "\n";
                        outlog << "Number of Parameters: " << entry->get_parameters().size() << "\n";
    
                        stringstream param_stream;
                        for (size_t j = 0; j < entry->get_parameters().size(); ++j) {
                            param_stream << entry->get_parameters()[j];
                            if (j < entry->get_parameters().size() - 1) {
                                param_stream << ", ";
                            }
                        }
    
                        outlog << "Parameter Details: " << param_stream.str() << "\n";
                    }
    
                    outlog << endl;
                }
            }
        }
    }
    
    
};
