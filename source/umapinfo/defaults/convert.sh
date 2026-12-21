#!/usr/bin/env sh

# Convert to C array contents.
xxd -i "${1}" | sed '1d; /^};$/d; /_len =/d' > "${1}.h"
