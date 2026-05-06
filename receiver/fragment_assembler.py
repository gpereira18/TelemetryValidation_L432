import time

from fault_logger import log_frag_timeout, log_frag_missing

FRAG_TIMEOUT_S = 0.200
FRAG_LAST = 0x04

class FragmentAssembler:
    def __init__(self):
        self._reset()

    def _reset(self):
        self.buffer = b""
        self.expected_count = 0
        self.expected_index = 0
        self.start_time = None
        self.type_upper = None

    def feed(self, type_upper, flags, payload):
        frag_index = payload[0]
        frag_count = payload[1]
        frag_data = payload[2:]

        if frag_index == 0:
            self.buffer = frag_data
            self.expected_count = frag_count
            self.expected_index = 1
            self.start_time = time.monotonic()
            self.type_upper = type_upper
        else:
            if self.start_time is None:
                log_frag_missing()
                return None
            if frag_index != self.expected_index:
                log_frag_missing()
                self._reset()
                return None
            self.buffer += frag_data
            self.expected_index += 1

        if flags & FLAG_LAST:
            if frag_index != frag_count -1:
                log_frag_missing()
                self._reset()
                return None
            result = (self.type_upper, self.buffer)
            self._reset()
            return result
        
        return None

    def check_timeout(self):
        if self.start_time is None:
            return
        if time.monotonic() - self.start_time > FRAG_TIMEOUT_S:
            log_frag_timeout()
            self._reset()
    
