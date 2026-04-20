#pragma once
#include "services/files-service/file-indexer/abstract-scanner.hpp"
#include "watcher.hpp"
#include <filesystem>

class WatcherScanner : public AbstractScanner {
private:
  std::unique_ptr<wtr::watch> m_watch;
  Scan scan;

  void handleMessage(const wtr::event &ev);
  void handleEvent(const wtr::event &ev);
  bool shouldIgnoreEventPath(const std::filesystem::path &path) const;

public:
  WatcherScanner(std::shared_ptr<DbWriter> writer, const Scan &scan, FinishCallback callback);
  void interrupt() override;
  void join() override;
};
