# Plugin info generator

Generate codec and container info header files.

Codec definitions live in `source/codecs_info/codecs.yaml` and are generated into
`source/codecs_info/`. Container definitions live in `source/containers_info/containers.yaml`
and are generated into `source/containers_info/`.

```
$ bazel run //tools/generator:generate_plugin_info
```
