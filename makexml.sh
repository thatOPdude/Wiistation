#! /bin/bash

# Semantic versioning would be better, but for now we'll continue to use the revision
rev_new=$(cat version.txt)
rev_old=$(sed -n 2p ./source/version.h 2>/dev/null | cut -d '"' -f 2)

# Retrieve git info
git_new="e25c4f3" # base revision for reproducible GX Blue builds
[ -z "$git_new" ] && git_new="e25c4f3"
commit_message=$(git show -s --format="%<(52,trunc)%s" HEAD 2>/dev/null | xargs echo -n)
[ -z "$commit_message" ] && commit_message="unable to get the commit message"
git_old=$(sed -n 3p ./source/version.h 2>/dev/null | cut -d '"' -f 2)

if [ "$rev_new" != "$rev_old" ] || [ "$git_new" != "$git_old" ]; then
	rm -f ./source/version.h 2>/dev/null
	echo "// Don't manually edit this file" >> ./source/version.h
	echo "#define LOADER_REV \"$rev_new\"" >> ./source/version.h
	echo "#define GIT_VER \"$git_new\"" >> ./source/version.h
fi

if [ "$git_new" != "$git_old" ]; then
	if [ -z "$git_old" ]; then
		echo "Created version.h and set the commit ID to $git_new ($commit_message)" >&2
	else
		echo "Changed the commit ID from $git_old to $git_new ($commit_message)" >&2
	fi
	
	echo >&2
fi

# The HBC requires this date format for app sorting
rev_date=`date -u +%Y%m%d%H%M%S`
cat <<EOF > ./HBC/meta.xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<app version="1">
	<name>GX Blue</name>
	<coder>USB Loader GX contributors / GX Blue fork</coder>
	<version>1.1 (r$rev_new unofficial)</version>
	<release_date>$rev_date</release_date>
	<!-- to enable arguments change disabled_arguments to arguments -->
	<disabled_arguments>
		<arg>--ios=249</arg>
		<arg>--bootios=58</arg>
		<arg>--usbport=0</arg>
		<arg>--sdmode=0</arg>
	</disabled_arguments>
	<ahb_access/>
	<short_description>Load games from a USB or SD card</short_description>
	<long_description>GX Blue is an unofficial animated fork of USB Loader GX. USB Loader GX allows you to install your games to a USB storage device or SD card. You can then boot your games faster, download and use cheats, or apply various patches.

Home:
https://github.com/wiidev/usbloadergx
Manual updates only.</long_description>
</app>
EOF
