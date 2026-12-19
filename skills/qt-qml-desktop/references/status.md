# Status messages

Reserve a stable footer slot beside persistent indicators and zoom. Show one current transient message. Pair a severity icon or label with theme roles for neutral, progress, success, warning and error. Verify contrast against the actual footer. Let text elide before it moves persistent controls. Provide full text and Copy by keyboard and pointer. Keep blocking errors and required decisions at their source.

## Ownership contract

- A C++ service exposes observable text and type. show(type, text) immediately replaces the current entry, increments a generation and returns a move-only RAII handle. Hold it in the operation or coroutine frame through success, failure and cancellation. A discarded temporary releases immediately.
- update on the current handle replaces its message. Start a five-second minimum visible interval on show or a meaningful change such as completion. Coalesce progress ticks. Identical updates must not prolong the interval.
- Destruction releases ownership. Clear only when released AND at least five seconds have elapsed since that visible change. If already elapsed, clear immediately. Otherwise arm a single-shot timer for the remainder using monotonic time. Never sleep on the GUI thread.
- New messages supersede old ones immediately. Ignore stale updates, releases and timer callbacks. Recheck generation, release state and deadline on timeout. Never revive superseded messages. Serialize mutations on the GUI thread, guard owner lifetime and invalidate moved-from handles.

## Deterministic tests

With a fake clock, release A at 100 ms. It remains at 4999 ms and clears at 5000 ms. Hold B for eight seconds and release for immediate clearing. Replace A with B at two seconds and release B immediately. A's timeout at five seconds cannot clear B before seven. Test a late A update, a moved handle, cancellation, completion text and shutdown.
