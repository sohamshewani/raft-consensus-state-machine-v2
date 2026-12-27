```cpp
#include <raft.h>
#include <iostream>
#include <thread>
#include <functional>
#include <vector>
#include <unordered_map>

using namespace std::chrono_literals;

namespace raft {
	IRaftServer::IRaftServer(int id) : id_(id), term_(1), state_(State::FOLLOWER), stopFlag_{false} {}
	IRaftServer::~IRaftServer() {}
	noexcept void IRaftServer::set_state_machine(std::shared_ptr<IStateMachine> stateMachine) {
		stateMachine_ = std::move(stateMachine);
	}
	noexcept void IRaftServer::start(const std::vector<int>& peers, int electionTimeoutMs, int heartbeatTimeoutMs) {
		electionTimeoutMs_ = electionTimeoutMs;
		heartbeatTimeoutMs_ = heartbeatTimeoutMs;
		peers_ = peers;
		runElectionTimer();
	}

	noexcept void IRaftServer::runElectionTimer() {
		std::thread{[this] { while (!stopFlag_.load()) {
			condVar_.wait_for(mutex_, std::chrono::milliseconds(electionTimeoutMs_));
			if (state_ == State::FOLLOWER) {
				transitionToCandidate();
			}
		}}}.detach();
	}

	noexcept void IRaftServer::transitionToFollower() {
		std::unique_lock<std::mutex> lock(mutex_);
		state_ = State::FOLLOWER;
		role_ = Role::FOLLOWER;
		voteReceivedCount_ = 0;
		condVar_.notify_all();
	}

	noexcept void IRaftServer::transitionToCandidate() {
		std::unique_lock<std::mutex> lock(mutex_);
		term_++;
		voteInfo_ = {term_, id_};
		role_ = Role::CANDIDATE;
		for (auto& peer : peers_) {
			// Send request vote RPC to all peers
		}
		transitionToLeader();
	}

	noexcept void IRaftServer::transitionToLeader() {
		std::unique_lock<std::mutex> lock(mutex_);
		state_ = State::LEADER;
		role_ = Role::LEADER;
		sendHeartbeat();
	}

	noexcept void IRaftServer::sendHeartbeat() {
		// Send heartbeat to all peers
	}

} // namespace raft
