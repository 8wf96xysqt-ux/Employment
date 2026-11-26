#pragma once

class INode;
class BlackBoard;

class SpikeEnemyTree
{
public:
    static INode* Build(BlackBoard* blackBoard);
};