#!/usr/bin/env python3
"""Generate C++ info headers from YAML codec and container definition files."""

import os
import re
import uuid
from pathlib import Path
import yaml
from jinja2 import Environment, FileSystemLoader

WORKSPACE = Path(os.environ["BUILD_WORKSPACE_DIRECTORY"])
CODECS_CONFIG_FILENAME = "codecs.yaml"
CODECS_TEMPLATE_FILENAME = "codec_info.h.j2"
CONTAINERS_CONFIG_FILENAME = "containers.yaml"
CONTAINERS_TEMPLATE_FILENAME = "container_info.h.j2"
CODECS_INFO_DIRNAME = "codecs_info"
CONTAINERS_INFO_DIRNAME = "containers_info"


def parse_uuid_from_file(path: Path) -> list[int] | None:
    """Extract UUID bytes from an existing generated header, or None if not found.

    @param path: The Path to the source file containing the UUID definition
    @return: A list of 16 integers representing UUID bytes (big-endian), or None if not found
    @raises: RuntimeError if regex pattern matching fails to extract valid UUID format
    """
    try:
        content = path.read_text()
        match = re.search(r"\.uuid\s*=\s*\{([^}]+)\}", content)
        if match:
            hex_values = re.findall(r"0x[0-9a-fA-F]+", match.group(1))
            if len(hex_values) == 16:
                return [int(v, 16) for v in hex_values]
    except FileNotFoundError:
        pass
    return None


def format_uuid(codec_uuid: list[int]) -> str:
    """Format UUID bytes as a C++ brace-enclosed hex list.

    @param codec_uuid: A list of 16 integers representing UUID bytes (big-endian)
    @return: A string formatted as "{0x<big_endian_byte>, ...}"
    """
    pairs = [f"0x{b:02x}" for b in codec_uuid]
    return "{" + ", ".join(pairs) + "}"


def format_range(value: dict[str, int]) -> str:
    """Format a range mapping as a C++ designated initializer.

    Converts a dictionary defining bit depth ranges and defaults (min, max, default)
    into a C++ style string for encoder configuration.

    @param value: A dictionary containing "min", "max", and optionally "default" key-value pairs
    @return: A string formatted as ".min = 6, .max = 10, .defaultValue = 8" in braces
    """
    fields = [f".min = {value['min']}", f".max = {value['max']}"]
    if "default" in value:
        fields.append(f".defaultValue = {value['default']}")
    return "{" + ", ".join(fields) + "}"


def quality_mode(mode: str) -> str:
    """Format quality mode as integers for encoder configuration.

    @param mode: A string representing the quality mode to format
    @return: A formatted string representing the quality mode as C++ enum constant
    """
    return f"asInt(QualityMode::{mode})"


def cpp_bool(value: bool) -> str:
    """Convert Python bool to C++ literal.

    @param value: A Python boolean value (True or False)
    @return: The string "true" if v is True, otherwise "false"
    """
    return "true" if value else "false"


def to_snake_case(name: str) -> str:
    """Convert CamelCase encoder name to snake_case filename, stripping _info suffix.

    @param name: A string representing an encoder type identifier (e.g., "lib_AADAC")
    @return: A snake_case string suitable for use in filenames, without _info suffix
    """
    snake = re.sub(r"(?<!^)(?=[A-Z])", "_", name).lower()
    return snake.replace("_info", "")


def make_jinja_env(template_dir: Path) -> Environment:
    """Create a Jinja2 environment for code generation templates.

    @param template_dir: The Path to the directory containing templates
    @return: A configured Environment instance with shared filters registered
    """
    env = Environment(
        loader=FileSystemLoader(str(template_dir)),
        keep_trailing_newline=True,
        trim_blocks=True,
        lstrip_blocks=True,
    )
    env.filters["format_uuid"] = format_uuid
    env.filters["cpp_bool"] = cpp_bool
    return env


def make_encoder_path(encoder: dict, output_path: Path) -> Path:
    """Derive output header path from encoder type and optional platform.

    @param encoder: A dictionary containing the encoder configuration with at least a "name"
                key, optionally a "type" key (required, e.g., "vp9"), and optionally a
                "platform" key (e.g., "x86_64")
    @param output_path: The base Path where the generated C++ headers are written
    @return: A Path representing the generated C++ header file location
    """
    platform = encoder.get("platform")
    codec_type = encoder["type"]
    subdir = f"{codec_type}/{platform}" if platform else codec_type
    return (
        output_path
        / subdir
        / f"{to_snake_case(encoder['name']).removeprefix('lib_')}.h"
    )


def generate_codecs(source_path: Path, output_path: Path):
    """Generate C++ encoder info headers from YAML codec definition file(s).

    @param source_path: The Path to the directory holding the codec definitions
                    and templates.
    @param output_path: The Path where the generated C++ headers are written.
    @return: None
    """
    codecs_config_path = source_path / CODECS_CONFIG_FILENAME
    with open(codecs_config_path, encoding="utf-8") as codecs_config_fd:
        data = yaml.safe_load(codecs_config_fd)

    template_path = source_path / CODECS_TEMPLATE_FILENAME
    env = make_jinja_env(template_path.parent)
    env.filters["format_range"] = format_range
    env.filters["quality_mode"] = quality_mode

    template = env.get_template(template_path.name)

    for encoder in data["encoders"]:
        encoder_path = make_encoder_path(encoder, output_path)
        existing_uuid = parse_uuid_from_file(encoder_path)
        encoder["uuid"] = existing_uuid if existing_uuid else list(uuid.uuid4().bytes)
        encoder_path.parent.mkdir(parents=True, exist_ok=True)
        encoder_path.write_text(
            template.render(source=codecs_config_path.name, enc=encoder)
        )
        print(f"Generated: {encoder_path}")


def container_display_name(container: dict) -> str:
    """Derive the display name shown in Resolve for a container definition.

    @param container: A dictionary with at least a "name"
    @return: A human-readable container name.
    """
    if "display_name" in container:
        return container["display_name"]
    base = re.sub(r"(?<!^)(?=[A-Z])", " ", container["name"].removesuffix("Info"))
    return f"{base} (rck)"


def make_container_path(container: dict, output_path: Path) -> Path:
    """Derive the output header path from a container definition name.

    @param container: A dictionary containing the container configuration
                    with at least a "name" key
    @param output_path: The base Path where the generated C++ headers are written
    @return: A Path representing the generated C++ header file location
    """
    return output_path / f"{to_snake_case(container['name'])}.h"


def generate_containers(source_path: Path, output_path: Path):
    """Generate C++ container info headers from the YAML container definition file.

    @param source_path: The Path to the directory holding the container definitions
                    and templates.
    @param output_path: The Path where the generated C++ headers are written.
    @return: None
    """
    containers_config_path = source_path / CONTAINERS_CONFIG_FILENAME
    with open(containers_config_path, encoding="utf-8") as containers_config_fd:
        data = yaml.safe_load(containers_config_fd)

    template_path = source_path / CONTAINERS_TEMPLATE_FILENAME
    env = make_jinja_env(template_path.parent)

    template = env.get_template(template_path.name)

    for container in data["containers"]:
        container["display_name"] = container_display_name(container)
        container_path = make_container_path(container, output_path)
        existing_uuid = parse_uuid_from_file(container_path)
        container["uuid"] = existing_uuid if existing_uuid else list(uuid.uuid4().bytes)
        container_path.parent.mkdir(parents=True, exist_ok=True)
        container_path.write_text(
            template.render(source=containers_config_path.name, con=container)
        )
        print(f"Generated: {container_path}")


if __name__ == "__main__":
    codecs_info_path = WORKSPACE / "source" / CODECS_INFO_DIRNAME
    generate_codecs(
        source_path=codecs_info_path,
        output_path=codecs_info_path,
    )
    containers_info_path = WORKSPACE / "source" / CONTAINERS_INFO_DIRNAME
    generate_containers(
        source_path=containers_info_path,
        output_path=containers_info_path,
    )
