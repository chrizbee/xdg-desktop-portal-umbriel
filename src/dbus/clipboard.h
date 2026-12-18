#pragma once

#include <functional>
#include <memory>
#include <string>

namespace sdbus {
  class IConnection;
  class IObject;
} // namespace sdbus

namespace xdpu {

  class DataControl;
  class Loop;

  // org.freedesktop.impl.portal.Clipboard for sessions of other portals. The owning portal accepts or refuses
  // RequestClipboard for its sessions, enables the clipboard when a session starts and removes the session when
  // it closes. Access is not limited further here: the frontend allows SetSelection and SelectionRead only while
  // the session is active.
  class ClipboardPortal {
  public:
    // Whether RequestClipboard may record the session: it must exist and must not have started yet.
    using RequestFilter = std::function<bool(const std::string& session)>;

    ClipboardPortal(Loop& loop, sdbus::IConnection& connection, sdbus::IObject& object, DataControl& dataControl);
    ~ClipboardPortal();

    ClipboardPortal(const ClipboardPortal&) = delete;
    ClipboardPortal& operator=(const ClipboardPortal&) = delete;

    void setRequestFilter(RequestFilter filter);
    // Enables the clipboard for a starting session that requested it. Returns whether the session has it.
    [[nodiscard]] bool enable(const std::string& session);
    // Sends an enabled session the current selection, as SelectionOwnerChanged does on a change. Call it once the
    // frontend has the Start response, so the session knows what was copied before it started.
    void announce(const std::string& session);
    // Forgets the session, ends its transfers and drops the selection it owns.
    void remove(const std::string& session);

  private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
  };

} // namespace xdpu
