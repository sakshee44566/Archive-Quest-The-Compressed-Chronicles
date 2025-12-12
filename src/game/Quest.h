#pragma once

#include <string>

enum class QuestState { Accepted, Completed };

inline std::string toString(QuestState s) {
    switch (s) {
    case QuestState::Accepted: return "Accepted";
    case QuestState::Completed: return "Completed";
    }
    return "Unknown";
}

struct Quest {
    std::string id;
    QuestState state;
    std::string description;
};

