#!/usr/bin/env python3
"""Generate C++ encoder info headers from a YAML codec definition file."""

import uuid
import yaml
import os
import re
from pathlib import Path
from jinja2 import Environment, FileSystemLoader

WORKSPACE = Path(os.environ["BUILD_WORKSPACE_DIRECTORY"])


def parse_uuid_from_file(path: Path) -> list[int] | None:
    """Extract UUID bytes from an existing generated header, or None if not found."""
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


def format_uuid(u: list[int]) -> str:
    """Format UUID bytes as a C++ brace-enclosed hex list."""
    pairs = [f"0x{b:02x}" for b in u]
    return "{" + ", ".join(pairs) + "}"


def format_range(value: dict[str, int]) -> str:
    """Format a range mapping as a C++ designated initializer."""
    fields = [f".min = {value['min']}", f".max = {value['max']}"]
    if "default" in value:
        fields.append(f".defaultValue = {value['default']}")
    return "{" + ", ".join(fields) + "}"


def quality_mode(mode: str) -> str:
    """Format quality mode as integers."""
    return f"asInt(QualityMode::{mode})"


def cpp_bool(v: bool) -> str:
    """Convert Python bool to C++ literal."""
    return "true" if v else "false"


def to_snake_case(name: str) -> str:
    """Convert CamelCase encoder name to snake_case filename, stripping _info suffix."""
    snake = re.sub(r"(?<!^)(?=[A-Z])", "_", name).lower()
    return snake.replace("_info", "")


def output_path_for(enc: dict, source_path: Path) -> Path:
    """Derive output header path from encoder type and optional platform."""
    platform = enc.get("platform")
    codec_type = enc["type"]
    subdir = f"{codec_type}/{platform}" if platform else codec_type
    return source_path / subdir / f"{to_snake_case(enc['name']).removeprefix('lib_')}.h"


def generate(source_path: Path):
    """Generate one header per encoder defined in the YAML file."""

    codecs_config_path = source_path / "codecs.yaml"
    with open(codecs_config_path) as f:
        data = yaml.safe_load(f)

    template_path = source_path / "codec_info.h.j2"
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

    for enc in data["encoders"]:
        out = output_path_for(enc, source_path)
        existing_uuid = parse_uuid_from_file(out)
        enc["uuid"] = existing_uuid if existing_uuid else list(uuid.uuid4().bytes)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(template.render(source=codecs_config_path.name, enc=enc))
        print(f"Generated {out}")


if __name__ == "__main__":
    source_path = WORKSPACE / "source" / "codecs"
    generate(Path(source_path))
