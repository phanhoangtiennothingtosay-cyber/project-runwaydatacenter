#!/usr/bin/env python3
"""Validate the indexed, source-backed hardware catalogue using Python's stdlib."""

from __future__ import annotations

import calendar
import json
import re
import sys
from datetime import date
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
CATALOG = ROOT / "data" / "hardware"
INDEX_PATH = CATALOG / "index.json"
SCHEMA_PATH = CATALOG / "schema" / "hardware-product.schema.json"
CUTOFF = "2019-12-31"
REQUIRED_RECORD_KEYS = {
    "schema_version",
    "id",
    "category",
    "manufacturer",
    "product_name",
    "lifecycle",
    "specifications",
    "provenance",
}
REQUIRED_LIFECYCLE_KEYS = {
    "announced_at",
    "released_at",
    "first_customer_shipment_at",
    "market_available_from",
    "market_available_by",
    "market_available_until",
    "public_datasheet_date",
}
REQUIRED_PROVENANCE_KEYS = {"sources", "uncertainties"}


def fail(message: str) -> None:
    raise ValueError(message)


def load_json(path: Path) -> Any:
    try:
        with path.open("r", encoding="utf-8") as stream:
            return json.load(stream)
    except (OSError, json.JSONDecodeError) as exc:
        fail(f"{path.relative_to(ROOT)}: invalid or unreadable JSON: {exc}")


def date_bounds(value: str) -> tuple[date, date]:
    """Return inclusive start/end bounds for YYYY, YYYY-MM, YYYY-MM-DD or YYYY-Qn."""
    quarter_match = re.fullmatch(r"(\d{4})-Q([1-4])", value)
    if quarter_match:
        year = int(quarter_match.group(1))
        quarter = int(quarter_match.group(2))
        first_month = ((quarter - 1) * 3) + 1
        last_month = first_month + 2
        return date(year, first_month, 1), date(
            year, last_month, calendar.monthrange(year, last_month)[1]
        )

    month_match = re.fullmatch(r"(\d{4})-(\d{2})", value)
    if month_match:
        year = int(month_match.group(1))
        month = int(month_match.group(2))
        return date(year, month, 1), date(year, month, calendar.monthrange(year, month)[1])

    day_match = re.fullmatch(r"(\d{4})-(\d{2})-(\d{2})", value)
    if day_match:
        parsed = date.fromisoformat(value)
        return parsed, parsed

    year_match = re.fullmatch(r"(\d{4})", value)
    if year_match:
        year = int(year_match.group(1))
        return date(year, 1, 1), date(year, 12, 31)

    fail(f"Unsupported date precision: {value}")
    raise AssertionError("unreachable")


def validate() -> int:
    schema = load_json(SCHEMA_PATH)
    if schema.get("$schema") != "https://json-schema.org/draft/2020-12/schema":
        fail("Hardware schema must declare JSON Schema 2020-12.")

    index = load_json(INDEX_PATH)
    if index.get("schema_version") != 1:
        fail("Unsupported hardware index schema_version.")

    scope = index.get("catalogue_scope", {})
    if scope.get("end") != CUTOFF or scope.get("end_inclusive") is not True:
        fail("Catalogue cutoff must be inclusive 2019-12-31.")

    records = index.get("records")
    if not isinstance(records, list) or not records:
        fail("Hardware index must contain at least one record.")

    seen_ids: set[str] = set()
    seen_paths: set[str] = set()
    indexed_paths: set[Path] = set()
    cutoff_date = date.fromisoformat(CUTOFF)

    for item in records:
        if not isinstance(item, dict):
            fail("Each index record must be an object.")

        record_id = item.get("id")
        relative_path = item.get("path")
        if not isinstance(record_id, str) or not record_id:
            fail("Index entry has a missing or invalid ID.")
        if record_id in seen_ids:
            fail(f"Duplicate hardware ID: {record_id}")
        seen_ids.add(record_id)

        if not isinstance(relative_path, str) or relative_path in seen_paths:
            fail(f"Missing or duplicate record path for {record_id}")
        seen_paths.add(relative_path)

        record_path = (ROOT / relative_path).resolve()
        try:
            record_path.relative_to(CATALOG.resolve())
        except ValueError:
            fail(f"Record path escapes catalogue directory: {relative_path}")
        if not record_path.is_file():
            fail(f"Indexed record file does not exist: {relative_path}")
        indexed_paths.add(record_path)

        record = load_json(record_path)
        missing = REQUIRED_RECORD_KEYS - record.keys()
        if missing:
            fail(f"{relative_path}: missing required keys: {sorted(missing)}")
        if record["schema_version"] != 1:
            fail(f"{relative_path}: unsupported record schema version.")
        if record["id"] != record_id:
            fail(f"{relative_path}: record ID does not match index.")
        if record.get("category") != item.get("category"):
            fail(f"{relative_path}: category does not match index.")
        if record.get("manufacturer") != item.get("manufacturer"):
            fail(f"{relative_path}: manufacturer does not match index.")
        if record.get("product_name") != item.get("product_name"):
            fail(f"{relative_path}: product name does not match index.")

        if not isinstance(record["specifications"], dict) or not record["specifications"]:
            fail(f"{relative_path}: specifications must be a non-empty object.")

        lifecycle = record["lifecycle"]
        missing_lifecycle = REQUIRED_LIFECYCLE_KEYS - lifecycle.keys()
        if missing_lifecycle:
            fail(f"{relative_path}: lifecycle missing keys: {sorted(missing_lifecycle)}")

        for date_key in ("market_available_from", "market_available_by"):
            date_value = lifecycle.get(date_key)
            if date_value is not None:
                start_date, end_date = date_bounds(date_value)
                compared_date = start_date if date_key == "market_available_from" else end_date
                if compared_date > cutoff_date:
                    fail(f"{relative_path}: {date_key} is after the 2019-12-31 cutoff.")

        provenance = record["provenance"]
        if REQUIRED_PROVENANCE_KEYS - provenance.keys():
            fail(f"{relative_path}: provenance must include sources and uncertainties.")
        sources = provenance["sources"]
        if not isinstance(sources, list) or not sources:
            fail(f"{relative_path}: every record must have at least one source.")

        for source in sources:
            url = source.get("url")
            if not isinstance(url, str) or not url.startswith("https://"):
                fail(f"{relative_path}: source URL must use HTTPS.")
            if not source.get("supports"):
                fail(f"{relative_path}: source must identify supported fields.")

    actual_paths = {
        path.resolve()
        for path in CATALOG.rglob("*.json")
        if path != INDEX_PATH and path != SCHEMA_PATH
    }
    unindexed = actual_paths - indexed_paths
    if unindexed:
        relative = sorted(str(path.relative_to(ROOT)) for path in unindexed)
        fail(f"Unindexed hardware records found: {relative}")

    print(
        f"Hardware catalogue valid: {len(records)} records, "
        f"{len(seen_ids)} unique IDs, cutoff {CUTOFF}."
    )
    return len(records)


if __name__ == "__main__":
    try:
        validate()
    except (ValueError, TypeError, KeyError) as error:
        print(f"Hardware catalogue validation failed: {error}", file=sys.stderr)
        sys.exit(1)
