#!/usr/bin/env python3
"""Preview or fast-forward AzerothCore and its installed Git modules."""

import argparse
from pathlib import Path
import subprocess
import sys


def git(repo, *args):
    result = subprocess.run(["git", "-C", str(repo), *args], capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(result.stderr.strip() or result.stdout.strip() or f"git {args[0]} failed")
    return result.stdout.strip()


def state(repo):
    branch = git(repo, "branch", "--show-current")
    if not branch:
        raise RuntimeError("detached HEAD")
    if git(repo, "status", "--porcelain", "--untracked-files=normal", "--ignore-submodules=none"):
        raise RuntimeError("local changes or untracked files")
    for marker in ("MERGE_HEAD", "CHERRY_PICK_HEAD", "REVERT_HEAD", "rebase-merge", "rebase-apply", "sequencer"):
        if (repo / git(repo, "rev-parse", "--git-path", marker)).exists():
            raise RuntimeError("Git operation in progress")
    fmt = "%(upstream:remotename)%09%(upstream:remoteref)"
    upstream = git(repo, "for-each-ref", "--format=" + fmt, "refs/heads/" + branch)
    if "\t" not in upstream:
        raise RuntimeError(f"{branch} has no remote tracking branch")
    remote, ref = upstream.split("\t")
    if remote == "." or not ref.startswith("refs/heads/"):
        raise RuntimeError("expected a remote branch")
    return branch, git(repo, "rev-parse", "HEAD"), remote, ref


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("core", type=Path, help="AzerothCore checkout root")
    parser.add_argument("--apply", action="store_true", help="advance branches after successful preflight")
    parser.add_argument("--offline", action="store_true", help="only inspect local checkout state")
    args = parser.parse_args()
    if args.apply and args.offline:
        parser.error("--apply requires fetching")
    root = args.core.resolve()
    modules = root / "modules"
    if not (root / ".git").exists() or not (modules / "CMakeLists.txt").is_file():
        parser.error("expected an AzerothCore Git checkout with modules/CMakeLists.txt")

    repos = [root]
    tracked = git(root, "ls-files", "--stage", "-z", "--", "modules")
    pinned = {row.split("\t", 1)[1] for row in tracked.split("\0") if row.startswith("160000 ")}
    for path in sorted(modules.iterdir()):
        if f"modules/{path.name}" in pinned:
            print(f"Skipped pinned Git submodule {path.name}")
        elif path.is_symlink():
            print(f"Skipped symlink {path.name}")
        elif path.is_dir():
            if (path / ".git").exists():
                repos.append(path)
            else:
                print(f"Skipped non-repository {path.name}")

    plan = []
    blocked = False
    for repo in repos:
        try:
            snapshot = state(repo)
            branch, head, remote, ref = snapshot
            print(f"{repo.name}: {branch} {head[:12]} -> {remote}/{ref[11:]}", flush=True)
            if args.offline:
                continue
            git(repo, "fetch", "--no-tags", "--no-recurse-submodules", "--", remote, ref)
            target = git(repo, "rev-parse", "FETCH_HEAD")
            if head == target:
                print("  Current")
            elif git(repo, "merge-base", head, target) != head:
                raise RuntimeError("local branch is ahead or diverged")
            else:
                print(f"  Fast-forward to {target[:12]}")
                plan.append((repo, snapshot, target))
        except (RuntimeError, OSError) as error:
            print(f"{repo.name}: {error}", file=sys.stderr)
            blocked = True
    if blocked:
        print("Preflight failed. No branches advanced.", file=sys.stderr)
        return 1
    if args.offline:
        return 0
    if not args.apply:
        print(f"Preview: {len(plan)} updates. Use --apply to fetch again and update.")
        return 0
    for repo, snapshot, target in plan:
        try:
            if state(repo) != snapshot:
                raise RuntimeError("checkout changed during preflight")
            git(repo, "merge", "--ff-only", "--no-overwrite-ignore", "--no-autostash", target)
            print(f"Updated {repo.name} to {target[:12]}")
        except (RuntimeError, OSError) as error:
            print(f"Stopped at {repo.name}: {error}. Earlier updates remain applied.", file=sys.stderr)
            return 1
    print(f"Updated {len(plan)} repositories.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
