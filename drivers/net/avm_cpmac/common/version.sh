#!/bin/bash
prog="${0##*/}"
base=$(dirname $(which $0))

cd -P $(realpath $base/..)
repo_top=$(pwd)

url=$(svn info $repo_top | grep URL)
version=$(echo "$url" | sed -ne 's/^.*\/\([0-9.]\+\)-[^\/]*/\1/p;q')
version="${version:-$(echo "$url" | sed -e 's,^.*/branches/\(.*\)\(/.*\)\?$,\1 (branch),')}"
svn_rev=$(svnversion -cn $repo_top)

date=$(date +"%a  %e.%m.%Y  %H:%M:%S")

echo "$version  -  Revision $svn_rev  -  "
