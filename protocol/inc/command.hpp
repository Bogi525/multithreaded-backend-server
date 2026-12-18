#ifndef _command_hpp_
#define _command_hpp_

#include <vector>
#include <string>

enum class CommandType {
    UNKNOWN,
    PING,
    GET,
    SET,
    DEL,
    AUTH,
    REGISTER
};

struct Command {
    CommandType type = CommandType::UNKNOWN;
    std::vector<std::string> args;
};

#endif