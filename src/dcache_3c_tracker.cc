#include "dcache_3c_tracker.h"

#include <list>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct IdealCacheState {
  size_t capacity_lines = 1;
  std::list<Addr> lru_lines;
  std::unordered_map<Addr, std::list<Addr>::iterator> lru_pos;
  std::unordered_set<Addr> seen_lines;

  void reset(size_t new_capacity_lines) {
    capacity_lines = new_capacity_lines ? new_capacity_lines : 1;
    lru_lines.clear();
    lru_pos.clear();
    seen_lines.clear();
  }

  void touch(Addr line_addr) {
    auto pos_it = lru_pos.find(line_addr);
    if (pos_it != lru_pos.end()) {
      lru_lines.erase(pos_it->second);
      lru_lines.push_front(line_addr);
      pos_it->second = lru_lines.begin();
      return;
    }

    lru_lines.push_front(line_addr);
    lru_pos[line_addr] = lru_lines.begin();
    if (lru_lines.size() > capacity_lines) {
      Addr victim = lru_lines.back();
      lru_lines.pop_back();
      lru_pos.erase(victim);
    }
  }

  Dcache_3C_Miss_Type record_access(Addr line_addr, Flag miss) {
    const bool seen_before = seen_lines.find(line_addr) != seen_lines.end();
    const bool ideal_hit = lru_pos.find(line_addr) != lru_pos.end();

    seen_lines.insert(line_addr);
    touch(line_addr);

    if (!miss)
      return DCACHE_3C_MISS_NONE;
    if (!seen_before)
      return DCACHE_3C_MISS_COMPULSORY;
    if (ideal_hit)
      return DCACHE_3C_MISS_CONFLICT;
    return DCACHE_3C_MISS_CAPACITY;
  }
};

std::vector<IdealCacheState> g_dcache_3c_states;

}  // namespace

extern "C" {

void dcache_3c_tracker_init(uns8 proc_id, uns cache_size, uns assoc, uns line_size) {
  (void)assoc;
  if (g_dcache_3c_states.size() <= proc_id)
    g_dcache_3c_states.resize(proc_id + 1);

  size_t capacity_lines = 1;
  if (line_size)
    capacity_lines = cache_size / line_size;
  g_dcache_3c_states[proc_id].reset(capacity_lines);
}

Dcache_3C_Miss_Type dcache_3c_tracker_record_access(uns8 proc_id, Addr line_addr, Flag miss) {
  if (g_dcache_3c_states.size() <= proc_id)
    g_dcache_3c_states.resize(proc_id + 1);
  return g_dcache_3c_states[proc_id].record_access(line_addr, miss);
}

}  // extern "C"
