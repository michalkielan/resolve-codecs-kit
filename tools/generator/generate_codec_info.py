#!/usr/bin/env python3
"""Generate C++ encoder info headers from a YAML codec definition file."""

import os
import re
import uuid
from pathlib import Path
import yaml
from jinja2 import Environment, FileSystemLoader

WORKSPACE = Path(os.environ["BUILD_WORKSPACE_DIRECTORY"])
CODECS_CONFIG_FILENAME = "codecs.yaml"
CODECS_TEMPLATE_FILENAME = "codec_info.h.j2"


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


def make_encoder_path(encoder: dict, source_path: Path) -> Path:
    """Derive output header path from encoder type and optional platform.

    @param encoder: A dictionary containing the encoder configuration with at least a "name"
                key, optionally a "type" key (required, e.g., "vp9"), and optionally a
                "platform" key (e.g., "x86_64")
    @param source_path: The base Path where the codec definition files are located
    @return: A Path representing the generated C++ header file location
    """
    platform = encoder.get("platform")
    codec_type = encoder["type"]
    subdir = f"{codec_type}/{platform}" if platform else codec_type
    return (
        source_path
        / subdir
        / f"{to_snake_case(encoder['name']).removeprefix('lib_')}.h"
    )


def generate(source_path: Path):
    """Generate C++ encoder info headers from YAML codec definition file(s).

    @param source_path: The Path to the source directory.
    @return: None
    """
    codecs_config_path = source_path / CODECS_CONFIG_FILENAME
    with open(codecs_config_path, encoding="utf-8") as codecs_config_fd:
        data = yaml.safe_load(codecs_config_fd)

    template_path = source_path / CODECS_TEMPLATE_FILENAME
    env = Environment(
        loader=FileSystemLoader(str(template_path.parent)),
        keep_trailing_newline=True,
        trim_blocks=True,
        lstrip_blocks=True,
    )
    env.filters["format_uuid"] = format_uuid
    env.filters["format_range"] = format_range
    env.filters["cpp_bool"] = cpp_bool
    env.filters["quality_mode"] = quality_mode

    template = env.get_template(template_path.name)

    for encoder in data["encoders"]:
        encoder_path = make_encoder_path(encoder, source_path)
        existing_uuid = parse_uuid_from_file(encoder_path)
        encoder["uuid"] = existing_uuid if existing_uuid else list(uuid.uuid4().bytes)
        encoder_path.parent.mkdir(parents=True, exist_ok=True)
        encoder_path.write_text(
            template.render(source=codecs_config_path.name, enc=encoder)
        )
        print(f"Generated: {encoder_path}")


if __name__ == "__main__":
    generate(source_path=WORKSPACE / "source" / "codecs")
