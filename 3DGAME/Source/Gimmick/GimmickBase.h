#pragma once
#include "../StageObject/StageObject.h"

class GimmickBase : public StageObject
{
public:
    virtual ~GimmickBase();

    virtual void Init();
    void Start() override;
    void Fin() override;
};

