#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include <utility>
#include "Pipe.h"
#include "KC.h"

class Manager
{
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, KC> kcs;
    std::unordered_map<int, std::pair<int, int>> connect;
    int PipeID = 1;
    int KCID = 1;

    std::vector<int> findPipesByName(const std::string& name) const;
    std::vector<int> findPipeRemont(bool remont) const;
    std::vector<int> findKCByName(const std::string& name) const;
    std::vector<int> findKCByProstoi(int procent) const;
    
    bool readconsolpipe(Pipe& pipe, int fixedmmpipe = 0);
    bool readconsolkc(KC& kc);

    void showAllPipes() const;
    void showAllKC() const;
    bool readKCpair(int& firstID, int& secondID) const;
public:
    void addPipe();
    void addKC();
    void lookPipes();
    void lookKC();
    void saveFile();
    void loadFile();

    void connectKC();
    void cheakConnect();
    void SortGrafs() const;
    void ShortWay() const;
    void MaxFlow() const;
};