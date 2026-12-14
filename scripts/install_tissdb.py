#!/usr/bin/env python3
"""
Quanta Memora - Unified Cross-Platform Setup & TissDB Installer (Windows & Linux/macOS)

Installs TissDB from https://github.com/drtamarojgreen/quanta_tissu (tissdb/)
into third_party/tissdb, configures and builds Quanta Memora with CMake,
loads SQL/templates.sql into TissDB, and optionally runs all unit and SORREL SDD tests.

Usage:
    python scripts/install_tissdb.py --build --load-sql --with-tests
"""

from __future__ import annotations

import argparse
import os
import platform
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

DEFAULT_REPO_URL = "https://github.com/drtamarojgreen/quanta_tissu.git"


def is_valid_tissdb(path: Path) -> bool:
    return (
        (path / "storage" / "lsm_tree.h").is_file()
        and (path / "query" / "parser.h").is_file()
        and (path / "query" / "executor.h").is_file()
    )


def run_cmd(cmd: list[str], cwd: Path | None = None, check: bool = True) -> subprocess.CompletedProcess:
    print(f"+ {' '.join(cmd)}")
    return subprocess.run(cmd, cwd=str(cwd) if cwd else None, check=check)


def find_binary(build_dir: Path, name: str) -> Path | None:
    candidates = [
        build_dir / f"{name}.exe",
        build_dir / name,
        build_dir / "Release" / f"{name}.exe",
        build_dir / "Release" / name,
        build_dir / "Debug" / f"{name}.exe",
        build_dir / "Debug" / name,
    ]
    for candidate in candidates:
        if candidate.is_file():
            return candidate
    return None


def install_tissdb(dest_dir: Path, repo_url: str, ref: str, source_dir: str, force: bool) -> None:
    if is_valid_tissdb(dest_dir) and not force:
        print(f"[ok] TissDB is already installed at {dest_dir} (pass --force to reinstall)")
        return

    dest_dir.parent.mkdir(parents=True, exist_ok=True)
    if dest_dir.exists():
        shutil.rmtree(dest_dir)

    if source_dir:
        src = Path(source_dir).resolve()
        if is_valid_tissdb(src / "tissdb"):
            src = src / "tissdb"
        if not is_valid_tissdb(src):
            raise SystemExit(f"[error] --source '{source_dir}' does not contain valid TissDB sources.")
        print(f"[1/4] Copying TissDB from local source: {src}")
        shutil.copytree(src, dest_dir)
        print(f"[ok] Installed TissDB to {dest_dir}")
        return

    if not shutil.which("git"):
        raise SystemExit("[error] git is required to download TissDB. Install git or pass --source.")

    with tempfile.TemporaryDirectory(prefix="memora-tissdb-") as tmp:
        tmp_path = Path(tmp)
        print(f"[1/4] Fetching tissdb from {repo_url}...")
        clone_cmd = ["git", "clone", "--depth", "1", "--filter=blob:none", "--sparse"]
        if ref:
            clone_cmd += ["--branch", ref]
        clone_cmd += [repo_url, str(tmp_path)]

        res = subprocess.run(clone_cmd, check=False)
        if res.returncode == 0:
            run_cmd(["git", "-C", str(tmp_path), "sparse-checkout", "set", "tissdb"])
        else:
            if tmp_path.exists():
                shutil.rmtree(tmp_path)
            fallback = ["git", "clone", "--depth", "1"]
            if ref:
                fallback += ["--branch", ref]
            fallback += [repo_url, str(tmp_path)]
            run_cmd(fallback)

        tissdb_src = tmp_path / "tissdb"
        if not is_valid_tissdb(tissdb_src):
            raise SystemExit("[error] Cloned repository did not contain tissdb/ sources.")
        shutil.copytree(tissdb_src, dest_dir)
        print(f"[ok] Installed TissDB to {dest_dir}")


def configure_and_build(repo_root: Path, build_dir: Path, dest_dir: Path, build_all: bool) -> None:
    if not shutil.which("cmake"):
        raise SystemExit("[error] cmake is required to build Quanta Memora.")

    print("[2/4] Configuring and building Quanta Memora via CMake...")
    cmake_cmd = ["cmake", "-S", str(repo_root), "-B", str(build_dir), f"-DMEMORA_TISSDB_DIR={dest_dir}"]
    if (
        platform.system() == "Windows"
        and not (build_dir / "CMakeCache.txt").is_file()
        and not shutil.which("cl")
        and shutil.which("mingw32-make")
    ):
        cmake_cmd += ["-G", "MinGW Makefiles"]

    run_cmd(cmake_cmd)

    if build_all:
        res = subprocess.run(["cmake", "--build", str(build_dir), "--parallel"], check=False)
        if res.returncode != 0:
            run_cmd(["cmake", "--build", str(build_dir)])
        print(f"[ok] Built all Quanta Memora targets in {build_dir}")
    else:
        run_cmd(["cmake", "--build", str(build_dir), "--target", "memora_tissdb_loader", "--parallel"])


def main() -> int:
    repo_root = Path(__file__).resolve().parent.parent

    parser = argparse.ArgumentParser(
        description="Install TissDB, build Quanta Memora, load templates SQL, and run SDD tests (Windows & Linux)."
    )
    parser.add_argument("--dest", default=str(repo_root / "third_party" / "tissdb"), help="TissDB install directory")
    parser.add_argument("--repo", default=DEFAULT_REPO_URL, help="Quanta Tissu git repository URL")
    parser.add_argument("--ref", default="", help="Optional git branch, tag, or commit")
    parser.add_argument("--source", default="", help="Copy tissdb from an existing local checkout")
    parser.add_argument("--sql", default=str(repo_root / "SQL" / "templates.sql"), help="SQL script to load into TissDB")
    parser.add_argument("--data-dir", default=str(repo_root / "data" / "tissdb"), help="TissDB database directory")
    parser.add_argument("--force", action="store_true", help="Reinstall TissDB even if already present")
    parser.add_argument("--build", action="store_true", help="Build all Quanta Memora targets via CMake")
    parser.add_argument("--load-sql", action="store_true", help="Load SQL template script into TissDB and verify")
    parser.add_argument("--with-tests", action="store_true", help="Run CTest (unit tests + SORREL SDD tests)")
    args = parser.parse_args()

    dest_dir = Path(args.dest).resolve()
    build_dir = repo_root / "build"

    print("====================================================")
    print(f"  Quanta Memora - TissDB Installer ({platform.system()})")
    print("====================================================")

    install_tissdb(dest_dir, args.repo, args.ref, args.source, args.force)

    do_build_all = args.build or args.with_tests
    if do_build_all or args.load_sql:
        configure_and_build(repo_root, build_dir, dest_dir, do_build_all)

    if args.load_sql:
        print("[3/4] Loading SQL template script into TissDB...")
        loader = find_binary(build_dir, "memora_tissdb_loader")
        if loader is None:
            raise SystemExit(f"[error] memora_tissdb_loader binary not found in {build_dir}")
        run_cmd([str(loader), "--sql", args.sql, "--db-dir", args.data_dir, "--verify"], cwd=repo_root)
        print(f"[ok] Loaded {args.sql} into TissDB ({args.data_dir})")

    if args.with_tests:
        print("[4/4] Running unit and SORREL SDD test suites...")
        run_cmd(["ctest", "--test-dir", str(build_dir), "--output-on-failure"], cwd=repo_root)
        print("[ok] All test suites passed")

    print("\nTissDB setup complete.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
