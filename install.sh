chmod 755 ./bazel-bin/resolve_codecs_kit.dvcp
mkdir -p /opt/resolve/IOPlugins/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/
cp ./bazel-bin/resolve_codecs_kit.dvcp /opt/resolve/IOPlugins/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp
