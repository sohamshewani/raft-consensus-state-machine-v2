```cpp
#pragma once
#include <vector>
#include <optional>
#include <string>
#include <memory>
#include <unordered_map>
#include <functional>
#include <atomic>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <iostream>

namespace raft {

enum class Role { FOLLOWER, CANDIDATE, LEADER };

using VoteRequest = std::pair<int, int>; // (term, candidateId)
using LogEntry = std::pair<int, std::string>; // (index, data)

class IStateMachine {
public:
	virtual ~IStateMachine() {}
	virtual void apply(const LogEntry& entry) = 0;
};

class IRaftServer {
public:
	IRaftServer(int id);
	virtual ~IRaftServer();
	virtual Role role() const = 0;
	void set_state_machine(std::shared_ptr<IStateMachine> stateMachine);
	void start(const std::vector<int>& peers, int electionTimeoutMs, int heartbeatTimeoutMs);
private:
	int id_;
	std::optional<VoteRequest> voteInfo_;
	Role role_; // The current role of the raft server
	std::shared_ptr<IStateMachine> stateMachine_; // State machine that applies log entries
	std::vector<int> peers_; // List of peer IDs
	enum class State { FOLLOWER, CANDIDATE, LEADER };
	State state_;
	int term_; // The current term
	int voteReceivedCount_ = 0; // Counter for votes received
	std::atomic<bool> stopFlag_{false};
	std::mutex mutex_;
	std::condition_variable condVar_;
	int electionTimeoutMs_, heartbeatTimeoutMs_;
	void transitionToFollower();
	void transitionToCandidate();
	void transitionToLeader();
	void runElectionTimer();
};

} // namespace raft
