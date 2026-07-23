/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1 [SSH: gonza-vps]
** File description:
** Config.hpp
*/

#pragma once

#include <string>
#include <vector>
#include <algorithm>

class Config {
    public:
        unsigned short port() const { return _port; }
        void setPort(unsigned short port) { _port = port; }
        unsigned int width() const { return _width; }
        void setWidth(unsigned int width) { _width = width; }
        unsigned int height() const { return _height; }
        void setHeight(unsigned int height) { _height = height; }
        unsigned int clientsNb() const { return _clientsNb; }
        void setClientsNb(unsigned int clientsNb) { _clientsNb = clientsNb; }
        unsigned int freq() const { return _freq; }
        void setFreq(unsigned int freq) { _freq = freq; }
        bool helpRequested() const { return _helpRequested; }
        void setHelpRequested(bool helpRequested) { _helpRequested = helpRequested; }

        const std::vector<std::string> &teamNames() const { return _teamNames; }
        void clearTeams() { _teamNames.clear(); }
        void addTeam(const std::string &name) { _teamNames.push_back(name); }
        bool hasTeam(const std::string &name) const
        {
            return std::find(_teamNames.begin(), _teamNames.end(), name)
                != _teamNames.end();
        }

    private:
        unsigned short _port = 4242;
        unsigned int _width = 10;
        unsigned int _height = 10;
        std::vector<std::string> _teamNames = {"team1", "team2"};
        unsigned int _clientsNb = 3;
        unsigned int _freq = 100;
        bool _helpRequested = false;
};
