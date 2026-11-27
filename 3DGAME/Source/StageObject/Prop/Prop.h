#pragma once
#include "../StageObject.h"

class CollisionAABB;

class Prop : public StageObject
{
public:
    Prop() = default;
    ~Prop() = default;

    void Start() override;
    StageObject* Clone() override;
};