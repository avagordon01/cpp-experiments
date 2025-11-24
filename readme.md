# cpp-experiments

## safe-buffered-string

clang "consumed annotation checking" https://clang.llvm.org/docs/AttributeReference.html#consumed-annotation-checking can be used to enforce that a string doesn't outlive it's buffer

## todo

- nonallocating / nonblocking attributes https://clang.llvm.org/docs/AttributeReference.html#performance-constraint-attributes
    - https://clang.llvm.org/docs/FunctionEffectAnalysis.html#the-nonblocking-and-nonallocating-attributes
    - https://clang.llvm.org/docs/RealtimeSanitizer.html
- coroutine heap allocation elision https://clang.llvm.org/docs/AttributeReference.html#coro-await-elidable
    - https://ericniebler.com/2020/11/08/structured-concurrency/
    - https://pigweed.dev/blog/05-coroutines.html
- async / await coroutines for multi-stage lifetime callbacks (e.g. order management)
- std executors senders / receivers
- called_once for linear types https://clang.llvm.org/docs/AttributeReference.html#called-once
- SCTP (reliable, ordered, message-based protocol)
    - asio https://think-async.com/Asio/asio-1.36.0/doc/asio/reference/generic__seq_packet_protocol.html
