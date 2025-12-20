#pragma once

#include "action.h"
#include "presentation.h"
#include <stack>
#include <memory>

class history
{
public:
    void push_action(std::unique_ptr<action> act)
    {
        undo_stack.push(std::move(act));
        while(!redo_stack.empty())
        {
            redo_stack.pop();
        }
    }

    bool can_undo()
    {
        return !undo_stack.empty();
    }

    bool can_redo()
    {
        return !redo_stack.empty();
    }

    void undo(presentation& pres)
    {
        if(!undo_stack.empty())
        {
            std::unique_ptr<action> act = std::move(undo_stack.top());
            undo_stack.pop();
            act->undo(pres);
            redo_stack.push(std::move(act));
        }
    }

    void redo(presentation& pres)
    {
        if(!redo_stack.empty())
        {
            std::unique_ptr<action> act = std::move(redo_stack.top());
            redo_stack.pop();
            act->execute(pres);
            undo_stack.push(std::move(act));
        }
    }

    void clear_history()
    {
        while(!undo_stack.empty())
        {
            undo_stack.pop();
        }
        while(!redo_stack.empty())
        {
            redo_stack.pop();
        }
    }

private:
    std::stack<std::unique_ptr<action>> undo_stack;
    std::stack<std::unique_ptr<action>> redo_stack;
};
