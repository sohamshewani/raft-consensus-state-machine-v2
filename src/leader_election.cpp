```cpp
#include <raft.h>

namespace raft {
	noexcept void IRaftServer::sendHeartbeat() {
		for (auto& peer : peers_) {
			// Send heartbeat to peer
		}
	}
} // namespace raft
