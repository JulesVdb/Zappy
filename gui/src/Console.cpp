/*
** EPITECH PROJECT, 2025
** G-YEP-400-LIL-4-1-zappy-1
** File description:
** Console.cpp
*/

#include "Console.hpp"
#include <unistd.h>
#include <sys/select.h>

std::vector<std::string> Console::poll()
{
    std::vector<std::string> lines;
    fd_set fds;
    struct timeval tv = {0, 0};

    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    if (select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) <= 0)
        return lines;
    if (!FD_ISSET(STDIN_FILENO, &fds))
        return lines;

    char buf[4096];
    ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
    if (n <= 0)
        return lines;
    _buffer.append(buf, static_cast<std::size_t>(n));

    std::size_t pos;
    while ((pos = _buffer.find('\n')) != std::string::npos) {
        std::string line = _buffer.substr(0, pos);
        _buffer.erase(0, pos + 1);
        if (!line.empty())
            lines.push_back(line);
    }
    return lines;
}
