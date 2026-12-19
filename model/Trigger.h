#ifndef OOP_TRIGGER_H
#define OOP_TRIGGER_H

class Lemming;
class Model;

enum class TriggerType {
    Umbrella,
    Shovel,
    Climber
};

class Trigger {
public:
    virtual ~Trigger() = default;
    virtual char symbol() const = 0;
    virtual bool isReusable() const { return false; }
    virtual void apply(Lemming& l, Model& m) = 0;
    virtual TriggerType getType() const = 0;
};

class UmbrellaTrigger : public Trigger {
public:
    char symbol() const override { return 'J'; }
    bool isReusable() const override { return true; }
    void apply(Lemming& l, Model& m) override;
    TriggerType getType() const override { return TriggerType::Umbrella; }
};

class ShovelTrigger : public Trigger {
public:
    char symbol() const override { return 'L'; }
    bool isReusable() const override { return false; }
    void apply(Lemming& l, Model& m) override;
    TriggerType getType() const override { return TriggerType::Shovel; }
};

class ClimberTrigger : public Trigger {
public:
    char symbol() const override { return '/'; }
    bool isReusable() const override { return true; }
    void apply(Lemming& l, Model& m) override;
    TriggerType getType() const override { return TriggerType::Climber;}
};

#endif //OOP_TRIGGER_H
