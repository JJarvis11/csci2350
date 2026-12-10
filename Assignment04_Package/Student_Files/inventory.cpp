// CSCI 2350 - Assignment 4 - Tasks B and C
// Name: Joseph Jarvis
// findItem is supplied. You write loadStock, printStock, and applySales.
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "inventory.h"

// Supplied. Returns the index of the item with this name.
// Throws a std::runtime_error when no item has that name.
std::size_t findItem(const std::vector<Item>& items, std::string name)
{
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        if (items[i].getName() == name)
            return i;
    }
    throw std::runtime_error("No item named " + name);
}

// ---------- Task B ----------

std::vector<Item> loadStock(std::string fileName)
{
    // TODO 1: open the file with std::ifstream.
    //         If it did not open, throw std::runtime_error("Cannot open " + fileName).
    std::ifstream file(fileName);
    if (!file) throw std::runtime_error("Cannot open " + fileName);
    // TODO 2: make an empty std::vector<Item>.
    std::vector<Item> items;
    // TODO 3: read the header line with std::getline. Do not use it.
    std::string line;
    std::getline(file, line);
    // TODO 4: for each other line:
    //         cut it with std::istringstream fields(line);
    //         read the name with std::getline(fields, name, ',');
    //         read the stock with fields >> stock;
    //         add Item(name, stock) to the vector with push_back.
    std::string name;
    int stock;
    while (std::getline(file, line)){
        std::istringstream fields(line);
        std::getline(fields, name, ',');
        fields >> stock;
        items.push_back(Item(name, stock));
    }
    // TODO 5: return the vector.
    return items;
}

void printStock(const std::vector<Item>& items)
{
    // TODO 1: loop over items and call print() on each one.
    //         Count the items that are low.
    int count = 0;
    for (std::size_t i = 0; i < items.size(); i++){
        items.at(i).print();
        if(items.at(i).isLow()) count++;
    }
    // TODO 2: print "Low items: " and the count, then "\n".
    std::cout << "Low items: " << count << "\n";
}

// ---------- Task C ----------

int applySales(std::vector<Item>& items, std::string fileName)
{
    // TODO 1: open the file. If it did not open, throw "Cannot open " + fileName.
    std::ifstream file(fileName);
    if (!file) throw std::runtime_error("Cannot open " + fileName);
    // TODO 2: skip the header line. Set a counter to 0.
    std::string line;
    std::getline(file, line);
    int count = 0;
    // TODO 3: for each other line, read the buyer, the item name, and the quantity:
    //         two std::getline(fields, x, ',') calls, then fields >> quantity.
    std::string buyer;
    std::string name;
    int quantity;
    while (std::getline(file, line)){
        std::istringstream fields(line);
        std::getline(fields, buyer, ',');
        std::getline(fields, name, ',');
        fields >> quantity;
    // TODO 4: inside a try block: find the item with findItem,
    //         call sell(quantity) on it, and add 1 to the counter.
    //         catch (const std::runtime_error& e): print
    //         "Skipped ", the buyer, ": ", e.what(), and "\n".
        try{
            int index = findItem(items, name);
            items.at(index).sell(quantity);
            count++;
        }
        catch (const std::runtime_error& e){
            std::cout << "Skipped " << buyer << ": " << e.what() << "\n";
        }
    }
    // TODO 5: return the counter.
    return count;
}
