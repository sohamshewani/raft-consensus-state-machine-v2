```cpp
#include <gtest/gtest.h>
#include <raft.h>

using namespace std::literals;

TEST(RaftServerTest, BasicOperation) {
	std::vector<int> peers = {0, 1, 2};
	int electionTimeoutMs = 300;
	int heartbeatTimeoutMs = 50;
	raft::IRaftServer server(0);

	server.set_state_machine(std::make_shared<MockStateMachine>("test").get()); // Mock state machine

	// Start the raft server
	server.start(peers, electionTimeoutMs, heartbeatTimeoutMs);
}

class MockStateMachine : public IStateMachine {
public:
	MockStateMachine(const std::string& name) : name_(name) {}
	void apply(const LogEntry& entry) override {
		std::cout << "Applied log entry: term=" << entry.first << ", data=" << entry.second << std::endl;
	}
private:
	std::string name_;
};

} // namespace raft
