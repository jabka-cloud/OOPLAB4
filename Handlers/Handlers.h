#pragma once
#include <memory>
#include <string>

class GameFacade;

class Handler {
protected:
    std::unique_ptr<Handler> next_;
    GameFacade& facade_;

public:
    explicit Handler(GameFacade& facade) : facade_(facade) {}
    virtual ~Handler() = default;

    Handler* setNext(std::unique_ptr<Handler> nextHandler) {
        next_ = std::move(nextHandler);
        return next_.get();
    }

    virtual std::string handle(std::string& cmd) {
        if (next_) {
            return next_->handle(cmd);
        }
        return "[ERROR] Неизвестная или некорректная команда: '" + cmd + "'.";
    }
};

class CreateHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class MoveHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class AttackHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class CollectHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class HealHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class BuildHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class ResearchHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class ProduceHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class DistributeHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class StatsHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};
class SetLoggerHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};

class SetFormatHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};
class HelpHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(std::string& cmd) override;
};
