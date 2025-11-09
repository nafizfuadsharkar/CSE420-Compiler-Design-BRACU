#include "scope_table.h"
#include <iostream>
#include <fstream>
using namespace std;

class symbol_table
{
private:
    scope_table *current_scope;
    int bucket_count;
    int current_scope_id;

public:
    symbol_table(int bucket_count)
    {
        this->bucket_count = bucket_count;
        this->current_scope = nullptr;
        this->current_scope_id = 1;
    }

    ~symbol_table()
    {
        while (current_scope != nullptr)
        {
            scope_table *temp = current_scope;
            current_scope = current_scope->get_parent_scope();
            delete temp;
        }
    }

    // creating new scope table 
    void enter_scope(ofstream &outlog)
    {
        scope_table *new_scope = new scope_table(bucket_count, current_scope_id++, current_scope);
        current_scope = new_scope;

        outlog << "New ScopeTable with ID " << current_scope->get_unique_id() << " created\n" << endl;

    }

    // scope ke remove kore deya manei exit hoye jabe
    void exit_scope(ofstream &outlog)
    {
        if (current_scope == nullptr)
        {
            return;
        }
        outlog << "ScopeTable with ID " << current_scope->get_unique_id() << " removed\n" << endl;
        scope_table *parent_scope = current_scope->get_parent_scope();
        delete current_scope;
        current_scope = parent_scope;
    }

    // table e insert korbe 
    bool insert(symbol_info *symbol)
    {
        if (current_scope == nullptr)
        {
            return false;
        }
        return current_scope->insert_in_scope(symbol);
    }

    // previous scope gulateo khuje dekhbe
    symbol_info *lookup(symbol_info *symbol)
    {
        scope_table *temp_scope = current_scope;
        while (temp_scope != nullptr)
        {
            symbol_info *found = temp_scope->lookup_in_scope(symbol);
            if (found != nullptr)
            {
                return found;
            }
            temp_scope = temp_scope->get_parent_scope();
        }
        return nullptr;
    }

    void print_current_scope(ofstream &outlog)
    {
        if (current_scope == nullptr)
        {
            return;
        }
        outlog << "###########################" << endl;
        current_scope->print_scope_table(outlog);
        outlog << "###########################" << endl;
    }

    void print_all_scopes(ofstream &outlog)
    {
        outlog << "#################################" << endl;
        scope_table *temp = current_scope;
        while (temp != nullptr)
        {
            temp->print_scope_table(outlog);
            temp = temp->get_parent_scope();
        }
        outlog << "#################################" << endl;
    }
};
