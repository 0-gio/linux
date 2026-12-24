#!/bin/sh -e
# SPDX-License-Identifier: GPL-2.0-only

make include/generated/uapi/linux/version.h
files=$(git grep -l KERNEL_VERSION | grep '\.[chsS]$')

# expand KERNEL_VERSION as unifdef can't handle function like macros yet (see unifdef3)
sed -Ee 's!^(.*)KERNEL_VERSION\([[:space:]]*([[:digit:]]+)[[:space:]]*,[[:space:]]*([[:digit:]]+)[[:space:]]*,[[:space:]]*([[:digit:]]+)[[:space:]]*\)(.*)$!\1(((\2) << 16) + ((\3) << 8) + (\4))\5 // ORIG BEFORE UNIFDEF: &!' \
	-i ${files}

unifdef -x2 -mf include/generated/uapi/linux/version.h ${files}

# restore unreplaced macros
sed -Ee 's!^.* // ORIG BEFORE UNIFDEF: (.*)$!\1!' \
	-i ${files}

git add ${files}

make mrproper
