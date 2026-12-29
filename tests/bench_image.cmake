# SPDX-License-Identifier: MIT
# Record the fixed host selection immediately after linking. A rehearsal
# can check this without starting an executable before the operator hold.
file(SHA256 "${IMAGE}" digest)
file(WRITE "${IMAGE}.bench" "teds-fake-image-1 ${SELECTION} ${digest}")
