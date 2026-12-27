```cpp
#include <raft.h>

namespace raft {
	noexcept void IRaftServer::compactLog(int startTerm) {
		if (term_ >= startTerm) {
			// Compact log from terms before startTerm
		}
	}
} // namespace raft
