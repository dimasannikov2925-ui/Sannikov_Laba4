#include "Manager.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <queue>

void Manager::addPipe()
{
    Pipe newPipe{};
    if (!readconsolpipe(newPipe)) return;
    pipes.emplace(PipeID, newPipe);
    PipeID++;
    std::cout << "Pipe added!\n";
}

void Manager::addKC()
{
    KC newKC{};
    if (!readconsolkc(newKC)) return;
    kcs.emplace(KCID, newKC);
    KCID++;
    std::cout << "KC added!\n";
}

std::vector<int> Manager::findPipesByName(const std::string& name) const
{
    std::vector<int> found;
    for (const auto& item : pipes)
    {
        if (item.second.GetNamepipe().find(name) != std::string::npos)
            found.push_back(item.first);
    }
    return found;
}

std::vector<int> Manager::findPipeRemont(bool remont) const
{
    std::vector<int> found;
    for (const auto& item : pipes)
    {
        if (item.second.GetRemontpipe() == remont)
            found.push_back(item.first);
    }
    return found;
}

std::vector<int> Manager::findKCByName(const std::string& name) const
{
    std::vector<int> found;
    for (const auto& item : kcs)
    {
        if (item.second.GetNamekc().find(name) != std::string::npos)
            found.push_back(item.first);
    }
    return found;
}

std::vector<int> Manager::findKCByProstoi(int procent) const
{
    std::vector<int> found;
    for (const auto& item : kcs)
    {
        if (item.second.GetKolvozehkc() <= 0) continue;
        double prostoi = (item.second.GetKolvozehkc() - item.second.Getzehrabot())
            * 100.0 / item.second.GetKolvozehkc();
        if (prostoi >= procent)
            found.push_back(item.first);
    }
    return found;
}

void Manager::showAllPipes() const
{
    if (pipes.empty())
    {
        std::cout << "Pipes have not!\n";
        return;
    }
    for (const auto& item : pipes)
    {
        std::cout << "\nID Pipe: " << item.first << "\n";
        std::cout << item.second;
    }
}

void Manager::showAllKC() const
{
    if (kcs.empty())
    {
        std::cout << "KC have not!\n";
        return;
    }
    for (const auto& item : kcs)
    {
        const KC& kc = item.second;
        std::cout << "\nID KC: " << item.first << "\n";
        std::cout << kc;
        double prostoi = (kc.GetKolvozehkc() - kc.Getzehrabot())
            * 100.0 / kc.GetKolvozehkc();
        std::cout << "Prostoi: " << prostoi << "%\n";
    }
}

void Manager::lookPipes()
{
    while (true)
    {
        std::cout << "\n1.Look Pipe by name\n";
        std::cout << "2.Look Pipe by remont\n";
        std::cout << "3.Show all Pipes\n";
        std::cout << "0.Back\n";

        char vvod;
        while (true)
        {
            std::cout << "Input: ";
            if ((std::cin >> vvod) && (vvod >= '0' && vvod <= '3') &&
                std::cin.peek() == '\n') break;
            if (std::cin.eof()) return;
            std::cout << "Input 0-3!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cerr << vvod << "\n";

        if (vvod == '0') return;
        if (vvod == '3')
        {
            showAllPipes();
            continue;
        }
        if (pipes.empty())
        {
            std::cout << "Pipes have not!\n";
            continue;
        }

        std::vector<int> found;
        if (vvod == '1')
        {
            std::string name;
            std::cout << "Input Pipe name: ";
            std::cin.ignore(10000, '\n');
            if (!std::getline(std::cin, name)) return;
            std::cerr << name << "\n";
            if (name.empty())
            {
                std::cout << "Name empty!\n";
                continue;
            }
            found = findPipesByName(name);
        }
        else
        {
            int remont;
            while (true)
            {
                std::cout << "Input remont (0 or 1): ";
                if ((std::cin >> remont) && (remont == 0 || remont == 1) &&
                    std::cin.peek() == '\n') break;
                if (std::cin.eof()) return;
                std::cout << "Input 0 or 1!\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
            std::cerr << remont << "\n";
            found = findPipeRemont(remont == 1);
        }

        if (found.empty())
        {
            std::cout << "Pipes not found!\n";
            continue;
        }
        for (int id : found)
        {
            std::cout << "\nID Pipe: " << id << "\n";
            std::cout << pipes.at(id);
        }

        std::cout << "\n1.Delete found Pipes\n";
        std::cout << "2.Redact found Pipes\n";
        std::cout << "0.Back\n";
        char action;
        while (true)
        {
            std::cout << "Input: ";
            if ((std::cin >> action) && (action >= '0' && action <= '2') &&
                std::cin.peek() == '\n') break;
            if (std::cin.eof()) return;
            std::cout << "Input 0-2!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cerr << action << "\n";
        if (action == '0') continue;

        std::vector<int> selected;
        if (!selectIDs(found, selected)) return;
        if (selected.empty())
        {
            std::cout << "Nothing selected!\n";
            continue;
        }

        if (action == '1')
        {
            for (int id : selected)
            {
                connect.erase(id);
                deleteByID(pipes, id);
            }

            std::cout << "Deleted Pipes: " << selected.size() << "\n";
        }
        else
        {
            int remont;
            while (true)
            {
                std::cout << "New remont status (0 or 1): ";
                if ((std::cin >> remont) && (remont == 0 || remont == 1) &&
                    std::cin.peek() == '\n') break;
                if (std::cin.eof()) return;
                std::cout << "Input 0 or 1!\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
            std::cerr << remont << "\n";
            for (int id : selected)
                pipes.at(id).SetRemontpipe(remont == 1);
            std::cout << "Changed Pipes: " << selected.size() << "\n";
        }
    }
}

void Manager::lookKC()
{
    while (true)
    {
        std::cout << "\n1.Look KC by name\n";
        std::cout << "2.Look KC by % prostoi\n";
        std::cout << "3.Show all KC\n";
        std::cout << "0.Back\n";

        char vvod;
        while (true)
        {
            std::cout << "Input: ";
            if ((std::cin >> vvod) && (vvod >= '0' && vvod <= '3') &&
                std::cin.peek() == '\n') break;
            if (std::cin.eof()) return;
            std::cout << "Input 0-3!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cerr << vvod << "\n";

        if (vvod == '0') return;
        if (vvod == '3')
        {
            showAllKC();
            continue;
        }
        if (kcs.empty())
        {
            std::cout << "KC have not!\n";
            continue;
        }

        std::vector<int> found;
        if (vvod == '1')
        {
            std::string name;
            std::cout << "Input KC name: ";
            std::cin.ignore(10000, '\n');
            if (!std::getline(std::cin, name)) return;
            std::cerr << name << "\n";
            if (name.empty())
            {
                std::cout << "Name empty!\n";
                continue;
            }
            found = findKCByName(name);
        }
        else
        {
            int procent;
            while (true)
            {
                std::cout << "Input minimum % prostoi (0-100): ";
                if ((std::cin >> procent) && procent >= 0 && procent <= 100 &&
                    std::cin.peek() == '\n') break;
                if (std::cin.eof()) return;
                std::cout << "Input 0-100!\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
            std::cerr << procent << "\n";
            found = findKCByProstoi(procent);
        }

        if (found.empty())
        {
            std::cout << "KC not found!\n";
            continue;
        }
        for (int id : found)
        {
            const KC& kc = kcs.at(id);
            std::cout << "\nID KC: " << id << "\n";
            std::cout << kc;
            double prostoi = (kc.GetKolvozehkc() - kc.Getzehrabot())
                * 100.0 / kc.GetKolvozehkc();
            std::cout << "Prostoi: " << prostoi << "%\n";
        }

        std::cout << "\n1.Delete found KC\n";
        std::cout << "2.Redact found KC\n";
        std::cout << "0.Back\n";
        char action;
        while (true)
        {
            std::cout << "Input: ";
            if ((std::cin >> action) && (action >= '0' && action <= '2') &&
                std::cin.peek() == '\n') break;
            if (std::cin.eof()) return;
            std::cout << "Input 0-2!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cerr << action << "\n";
        if (action == '0') continue;

        std::vector<int> selected;
        if (!selectIDs(found, selected)) return;
        if (selected.empty())
        {
            std::cout << "Nothing selected!\n";
            continue;
        }

        if (action == '1')
        {
            for (int id : selected)
            {
                std::vector<int> deletedConnect;

                for (const auto& item : connect)
                {
                    if (item.second.first == id ||
                        item.second.second == id)
                    {
                        deletedConnect.push_back(item.first);
                    }
                }

                for (int pipeID : deletedConnect)
                {
                    connect.erase(pipeID);
                }

                deleteByID(kcs, id);
            }

            std::cout << "Deleted KC: " << selected.size() << "\n";
        }
        else
        {
            for (int id : selected)
            {
                KC& kc = kcs.at(id);
                int rabot;
                std::cout << "ID KC: " << id << "\n";
                while (true)
                {
                    std::cout << "New working ZEH: ";
                    if ((std::cin >> rabot) && rabot >= 0 &&
                        rabot <= kc.GetKolvozehkc() && std::cin.peek() == '\n')
                        break;
                    if (std::cin.eof()) return;
                    std::cout << "Wrong kol-vo ZEH!\n";
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                }
                std::cerr << rabot << "\n";
                kc.Setzehrabot(rabot);
            }
            std::cout << "KC changed!\n";
        }
    }
}

void Manager::saveFile()
{
    std::string filename;
    std::cout << "Input filename: ";
    if (!(std::cin >> filename)) return;
    std::cerr << filename << "\n";

    if (filename == "log.txt")
    {
        std::cout << "NO! This LOG file!\n";
        return;
    }

    std::ofstream fout(filename);
    if (!fout)
    {
        std::cout << "File error!\n";
        return;
    }
    fout.precision(17);

    for (const auto& item : pipes)
    {
        const Pipe& pipe = item.second;
        fout << "PIPE\n";
        fout << item.first << "\n";
        fout << pipe.GetNamepipe() << "\n";
        fout << pipe.GetDlinapipe() << "\n";
        fout << pipe.GetMmpipe() << "\n";
        fout << pipe.GetRemontpipe() << "\n";
    }
    for (const auto& item : kcs)
    {
        const KC& kc = item.second;
        fout << "KC\n";
        fout << item.first << "\n";
        fout << kc.GetNamekc() << "\n";
        fout << kc.GetKolvozehkc() << "\n";
        fout << kc.Getzehrabot() << "\n";
        fout << kc.GetClasskc() << "\n";
    }
    for (const auto& item : connect)
    {
        fout << "CONNECTION\n";
        fout << item.first << "\n";
        fout << item.second.first << "\n";
        fout << item.second.second << "\n";
    }
    fout.close();
    if (fout)
        std::cout << "File saved!\n";
    else
        std::cout << "File save error!\n";
}

void Manager::loadFile()
{
    std::string filename;
    std::cout << "Input filename: ";
    if (!(std::cin >> filename)) return;
    std::cerr << filename << "\n";

    std::ifstream fin(filename);
    if (!fin)
    {
        std::cout << "File error!\n";
        return;
    }

    std::unordered_map<int, Pipe> newPipes;
    std::unordered_map<int, KC> newKcs;
    std::unordered_map<int, std::pair<int, int>> newConnect;
    int newPipeID = PipeID;
    int newKCID = KCID;
    bool error = false;
    std::string tip;

    while (fin >> tip)
    {
        int id;
        if (!(fin >> id) || id <= 0)
        {
            error = true;
            break;
        }

        if (tip == "PIPE")
        {
            Pipe pipe;
            if (!(fin >> pipe) || newPipes.find(id) != newPipes.end())
            {
                error = true;
                break;
            }
            newPipes[id] = pipe;
            if (id >= newPipeID) newPipeID = id + 1;
        }
        else if (tip == "KC")
        {
            KC kc;
            if (!(fin >> kc) || newKcs.find(id) != newKcs.end())
            {
                error = true;
                break;
            }
            newKcs[id] = kc;
            if (id >= newKCID) newKCID = id + 1;
        }
        else if (tip == "CONNECTION")
        {
            int firstID, secondID;

            if (!(fin >> firstID >> secondID) ||
                firstID <= 0 ||
                secondID <= 0 ||
                firstID == secondID ||
                newConnect.find(id) != newConnect.end())
            {
                error = true;
                break;
            }

            newConnect[id] = { firstID, secondID };
        }
        else
        {
            error = true;
            break;
        }
    }
    for (const auto& item : newConnect)
    {
        if (newPipes.find(item.first) == newPipes.end() ||
            newKcs.find(item.second.first) == newKcs.end() ||
            newKcs.find(item.second.second) == newKcs.end())
        {
            error = true;
            break;
        }
    }
    if (error || !fin.eof())
    {
        std::cout << "File load error!\n";
        return;
    }

    for (const auto& item : newPipes)
    {
        connect.erase(item.first);
        pipes[item.first] = item.second;
    }

    for (const auto& item : newKcs)
    {
        kcs[item.first] = item.second;
    }

    for (const auto& item : newConnect)
    {
        connect[item.first] = item.second;
    }
    PipeID = newPipeID;
    KCID = newKCID;
    std::cout << "File loaded!\n";
}

bool Manager::readconsolpipe(Pipe& pipe, int fixedmmpipe)
{
    std::string name;
    double dlina;
    int diametr, remont;

    std::cout << "\nRead Name Pipe: ";
    std::cin.ignore(10000, '\n');
    if (!std::getline(std::cin, name)) return false;
    while (name.empty())
    {
        std::cout << "No! Name Pipe pusto! Read: ";
        if (!std::getline(std::cin, name)) return false;
    }
    std::cerr << name << "\n";

    while (true)
    {
        std::cout << "Read dlina(km) Pipe: ";
        if ((std::cin >> dlina) && dlina > 0 && std::cin.peek() == '\n')
            break;
        if (std::cin.eof()) return false;
        std::cout << "No! Read positive dlina: \n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr.precision(17);
    std::cerr << dlina << "\n";

    if (fixedmmpipe == 0)
    {
        while (true)
        {
            std::cout << "Read diametr(mm) Pipe: ";

            if ((std::cin >> diametr) && chekmmpipe(diametr) &&
                std::cin.peek() == '\n')
                break;

            if (std::cin.eof()) return false;

            std::cout << "No! Read diametr:500/700/1000/1400\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }

        std::cerr << diametr << "\n";
    }
    else
    {
        diametr = fixedmmpipe;
    }

    while (true)
    {
        std::cout << "V remonte? Yes-1 / No-0: ";
        if ((std::cin >> remont) && (remont == 0 || remont == 1) &&
            std::cin.peek() == '\n')
            break;
        if (std::cin.eof()) return false;
        std::cout << "Input 0 or 1!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << remont << "\n";

    pipe.SetNamepipe(name);
    pipe.SetDlinapipe(dlina);
    pipe.SetMmpipe(diametr);
    pipe.SetRemontpipe(remont == 1);
    return true;
}

bool Manager::readconsolkc(KC& kc)
{
    std::string name;
    int vsego, rabot, clas;

    std::cout << "\nRead Name KC: ";
    std::cin.ignore(10000, '\n');
    if (!std::getline(std::cin, name)) return false;
    while (name.empty())
    {
        std::cout << "No! Name KC pusto! Read: ";
        if (!std::getline(std::cin, name)) return false;
    }
    std::cerr << name << "\n";

    while (true)
    {
        std::cout << "Read kol-vo ZEH in KC: ";
        if ((std::cin >> vsego) && vsego > 0 && std::cin.peek() == '\n')
            break;
        if (std::cin.eof()) return false;
        std::cout << "No! Read positive kol-vo ZEH!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << vsego << "\n";

    while (true)
    {
        std::cout << "Read working ZEH: ";
        if ((std::cin >> rabot) && rabot >= 0 && rabot <= vsego &&
            std::cin.peek() == '\n')
            break;
        if (std::cin.eof()) return false;
        std::cout << "No! Read working ZEH from 0 to total!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << rabot << "\n";

    while (true)
    {
        std::cout << "Read class KC: ";
        if ((std::cin >> clas) && clas > 0 && std::cin.peek() == '\n')
            break;
        if (std::cin.eof()) return false;
        std::cout << "No! Read positive class!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << clas << "\n";

    kc.SetNamekc(name);
    kc.SetKolvozehkc(vsego);
    kc.Setzehrabot(rabot);
    kc.SetClasskc(clas);
    return true;
}

void Manager::connectKC()
{
    if (kcs.size() < 2)
    {
        std::cout << "Malo KC! \n";
        return;
    }
    showAllKC();

    int firstID;
    int secondID;
    int diametr;
    while (true)
    {
        std::cout << "Input first ID KC: ";
        if ((std::cin >> firstID) && firstID > 0 && kcs.find(firstID) != kcs.end() && std::cin.peek() == '\n')
            break;
        if (std::cin.eof())
            return;
        std::cout << "HEBEPHO! \n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << firstID << '\n';
    while (true)
    {
        std::cout << "Input second ID KC: ";
        if ((std::cin >> secondID) && secondID > 0 && kcs.find(secondID) != kcs.end() && firstID != secondID && std::cin.peek() == '\n')
            break;
        if (std::cin.eof())
            return;
        std::cout << "HEBEPHO! \n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << secondID << '\n';
    while (true)
    {
        std::cout << "Input diametr Pipe: ";

        if ((std::cin >> diametr) && chekmmpipe(diametr) && std::cin.peek() == '\n')
            break;
        if (std::cin.eof())
            return;

        std::cout << "HEBEPHO! BBeduTe 500/700/1000/1400!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << diametr << "\n";
    int pipeID = 0;
    for (const auto& item : pipes)
    {
        if (item.second.GetMmpipe() == diametr && connect.find(item.first) == connect.end())
        {
            pipeID = item.first;
            break;
        }
    }
    if (pipeID == 0)
    {
        std::cout << "HeT Hopm Tpybu :( \n";

        Pipe newPipe{};

        if (!readconsolpipe(newPipe, diametr))
            return;

        pipes.emplace(PipeID, newPipe);
        pipeID = PipeID;
        PipeID++;

        std::cout << "Pipe added!\n";
    }

    connect[pipeID] = { firstID, secondID };

    std::cout << "Pipe " << pipeID << ": KC " << firstID << " -> KC " << secondID << "\n";
}
void Manager::cheakConnect()
{
    if (connect.empty())
    {
        std::cout << "No connections!\n";
        return;
    }

    for (const auto& item : connect)
    {
        std::cout << "Pipe ID: " << item.first << " | KC " << item.second.first << " -> KC " << item.second.second << "\n";
    }

    int id;

    while (true)
    {
        std::cout << "Input Pipe ID to disconnect (0 - Back): ";

        if ((std::cin >> id) && (id == 0 || connect.find(id) != connect.end()) &&  std::cin.peek() == '\n')
            break;

        if (std::cin.eof()) return;

        std::cout << "HEBEPHO ID!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    std::cerr << id << "\n";

    if (id == 0) return;

    connect.erase(id);

    std::cout << "Connection deleted!\n";
}

void Manager::SortGrafs() const
{
    if (kcs.empty())
    {
        std::cout << "KC have not!\n";
        return;
    }

    std::unordered_map<int, int> outdegree;
    std::unordered_map<int, bool> used;
    std::vector<int> result;

    for (const auto& item : kcs)
    {
        outdegree[item.first] = 0;
        used[item.first] = false;
    }
    for (const auto& item : connect)
    {
        outdegree[item.second.first]++;
    }
    for (int i = 0; i < kcs.size(); i++)
    {
        int currentID = 0;
        for (const auto& item : kcs)
        {
            if (outdegree[item.first] == 0 &&
                used[item.first] == false)
            {
                currentID = item.first;
                break;
            }
        }
        if (currentID == 0)
        {
            std::cout << "Cycle HauDeH!\n";
            return;
        }
        result.push_back(currentID);
        used[currentID] = true;
        for (const auto& item : connect)
        {
            if (item.second.second == currentID)
            {
                outdegree[item.second.first]--;
            }
        }
    }
    std::cout << "Sort result: ";

    for (int i = static_cast<int>(result.size()) - 1; i >= 0; i--)
    {
        std::cout << result[i] << " ";
    }

    std::cout << "\n";
}

bool Manager::readKCpair(int& firstID, int& secondID) const
{
    if (kcs.size() < 2)
    {
        std::cout << "Malo KC!\n";
        return false;
    }
    showAllKC();

    while (true)
    {
        std::cout << "Input first ID KC: ";
        if ((std::cin >> firstID) && firstID > 0 &&
            kcs.find(firstID) != kcs.end() && std::cin.peek() == '\n')
            break;
        if (std::cin.eof()) return false;
        std::cout << "HEBEPHO ID!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << firstID << "\n";

    while (true)
    {
        std::cout << "Input second ID KC: ";
        if ((std::cin >> secondID) && secondID > 0 &&
            kcs.find(secondID) != kcs.end() && firstID != secondID &&
            std::cin.peek() == '\n')
            break;
        if (std::cin.eof()) return false;
        std::cout << "HEBEPHO ID!\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    std::cerr << secondID << "\n";
    return true;
}

void Manager::ShortWay() const
{
    int firstID, secondID;
    if (!readKCpair(firstID, secondID)) return;

    const double INF = std::numeric_limits<double>::infinity();
    std::unordered_map<int, double> dist;
    std::unordered_map<int, bool> used;
    std::unordered_map<int, int> prevPipe;
    std::unordered_map<int, std::vector<int>> outgoing;

    for (const auto& item : kcs)
    {
        dist[item.first] = INF;
        used[item.first] = false;
    }
    for (const auto& item : connect)
    {
        outgoing[item.second.first].push_back(item.first);
    }
    dist[firstID] = 0;

    for (int i = 0; i < static_cast<int>(kcs.size()); i++)
    {
        int currentID = 0;
        double minDist = INF;

        
        for (const auto& item : kcs)
        {
            int id = item.first;
            if (!used[id] && dist[id] < minDist)
            {
                currentID = id;
                minDist = dist[id];
            }
        }

        if (currentID == 0 || currentID == secondID) break;
        used[currentID] = true;

       
        for (int pipeID : outgoing[currentID])
        {
            int nextID = connect.at(pipeID).second;
            double weight = pipes.at(pipeID).GetWeightpipe();

            if (used[nextID] || weight == INF) continue;

            double newDist = dist[currentID] + weight;
            if (newDist < dist[nextID])
            {
                dist[nextID] = newDist;
                prevPipe[nextID] = pipeID;
            }
        }
    }

    if (dist[secondID] == INF)
    {
        std::cout << "Way not found!\n";
        return;
    }

    std::vector<int> result;
    int currentID = secondID;
    while (currentID != firstID)
    {
        int pipeID = prevPipe.at(currentID);
        result.push_back(pipeID);
        currentID = connect.at(pipeID).first;
    }

    std::cout << "Shortest way: KC " << firstID;
    for (int i = static_cast<int>(result.size()) - 1; i >= 0; i--)
    {
        int pipeID = result[i];
        std::cout << " --(Pipe " << pipeID << ")-> KC "
            << connect.at(pipeID).second;
    }
    std::cout << "\nTotal length: " << dist[secondID] << " km\n";
}

void Manager::MaxFlow() const
{
    int firstID, secondID;
    if (!readKCpair(firstID, secondID)) return;

    std::unordered_map<int, std::unordered_map<int, long long>> residual;

    for (const auto& item : kcs)
        residual[item.first];

    for (const auto& item : connect)
    {
        int from = item.second.first;
        int to = item.second.second;
        int capacity = pipes.at(item.first).GetCapacitypipe();
        if (capacity == 0) continue;

        residual[from][to] += capacity;
        residual[to][from] += 0;
    }

    long long maxFlow = 0;
    while (true)
    {
        std::unordered_map<int, int> parent;
        std::queue<int> ochered;
        parent[firstID] = firstID;
        ochered.push(firstID);

   
        while (!ochered.empty() && parent.find(secondID) == parent.end())
        {
            int currentID = ochered.front();
            ochered.pop();

            for (const auto& item : residual.at(currentID))
            {
                int nextID = item.first;
                if (item.second > 0 && parent.find(nextID) == parent.end())
                {
                    parent[nextID] = currentID;
                    ochered.push(nextID);
                    if (nextID == secondID) break;
                }
            }
        }

        if (parent.find(secondID) == parent.end()) break;

 
        long long minFlow = std::numeric_limits<long long>::max();
        for (int to = secondID; to != firstID; to = parent.at(to))
        {
            int from = parent.at(to);
            if (residual[from][to] < minFlow)
                minFlow = residual[from][to];
        }


        for (int to = secondID; to != firstID; to = parent.at(to))
        {
            int from = parent.at(to);
            residual[from][to] -= minFlow;
            residual[to][from] += minFlow;
        }
        maxFlow += minFlow;
    }
    std::cout << "Max flow: " << maxFlow << " units\n";
}