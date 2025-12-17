#!/usr/bin/env python3

import sys
import subprocess
from pathlib import Path


# ---------- helpers ----------
def plugin_to_class_name(name):
    """my-target-name -> MyTargetName"""
    return "".join(part.capitalize() for part in name.split("-"))


def class_to_plugin_name(name):
    """MyTargetName -> my-target-name"""
    result = ""
    for char in name:
        if char.isupper() and result:
            result += "-"
        result += char.lower()
    return result


def normalize_name(user_input):
    if "-" in user_input:
        plugin_name = user_input.lower()
        class_name = plugin_to_class_name(plugin_name)
    else:
        class_name = user_input
        plugin_name = class_to_plugin_name(class_name)
    return plugin_name, class_name


def get_git_value(key, root):
    try:
        r = subprocess.run(
            ["git", "config", "--get", key],
            cwd=root,
            capture_output=True,
            text=True,
            check=True,
        )
        return r.stdout.strip()
    except Exception:
        return ""


def get_repo_url(root):
    try:
        r = subprocess.run(
            ["git", "remote", "get-url", "origin"],
            cwd=root,
            capture_output=True,
            text=True,
            check=True,
        )
        url = r.stdout.strip()

        if url.startswith("git@"):
            host, path = url[4:].split(":", 1)
            url = f"https://{host}/{path}"

        if url.endswith(".git"):
            url = url[:-4]

        return url
    except Exception:
        return "UNKNOWN_REPOSITORY_URL"

def replace_in_file(file_path, replacements):
    try:
        content = file_path.read_text(encoding="utf-8")
    except UnicodeDecodeError:
        # Binary or non-UTF8 file → skip
        return

    for old, new in replacements.items():
        content = content.replace(old, new)

    file_path.write_text(content, encoding="utf-8")

def generate_readme(root, plugin_name, class_name, description, author, mail, groups):
    readme_path = root / "README.md"
    print("Moving template README.md to utility/TEMPLATE_README.md")
    (root / "utility" / "TEMPLATE_README.md").write_text(
        (root / "README.md").read_text(encoding="utf-8"), encoding="utf-8"
    )
    (root / "README.md").unlink()
    print("Generating README.md")

    groups_str = ", ".join(groups)

    content = f"""# {class_name}

    {description}
    
    ## Plugin information
    
    - **Plugin name**: `{plugin_name}`
    - **Type**: Target
    - **Groups**: {groups_str}
    - **Author**: {author}
    - **Contact**: {mail}
    
    ## Build
    
    This plugin is built automatically as part of **nptoolv4**.
    
    If building standalone in your project as duplicate :

    Create or modify duplicate.cmake by adding:

    ```bash
    add_subdirectory(my-target-name)
    include_directories(${{duplicate_include_dir}})
    ```

    Create or modify local_plugin.list by adding:

    ```bash
    my-target-name my-target-name libNPMyTargetName.dylib
    ```
    Then at the root of your project, do:

    ```bash
    mkdir build install
    cmake -B build -DCMAKE_INSTALL_PREFIX=install .
    make install
    """

# ---------- main ----------

def main():
    if len(sys.argv) != 2:
        print("Usage: python3 utility/generate.py MyTargetName or my-target-name")
        sys.exit(1)

    user_input = sys.argv[1]
    plugin_name, class_name = normalize_name(user_input)

    root = Path(__file__).parents[1]

    if not (root / ".git").exists():
        print("Error: this script must be run inside a git repository (a fork).")
        sys.exit(1)

    print("\n=== nptool plugin generator ===")
    print(f"Plugin name : {plugin_name}")
    print(f"Class name  : {class_name}\n")

    description = input("Short description: ").strip()

    default_author = get_git_value("user.name", root) or "Unknown"
    author = input(f"Author [{default_author}]: ").strip() or default_author

    default_mail = get_git_value("user.email", root) or "unknown@unknown"
    mail = input(f"Email [{default_mail}]: ").strip() or default_mail

    groups_input = input("Associated groups (comma-separated, empty = TARGET): ").strip()
    if groups_input:
        groups = ", ".join(g.strip().upper() for g in groups_input.split(","))
    else:
        groups = "TARGET"

    repo_url = get_repo_url(root)

    replacements = {
        "target-template": plugin_name,
        "TargetTemplate": class_name,
        "TARGET_TEMPLATE_URL": repo_url,
        "TARGET_TEMPLATE_AUTHOR": author,
        "TARGET_TEMPLATE_MAIL": mail,
        "TARGET_TEMPLATE_DESCRIPTION": description,
        "TARGET_TEMPLATE_GROUPS": groups,
    }

    generate_readme(root, plugin_name, class_name, description, author, mail, groups)

    # Replace file contents
    for path in root.rglob("*"):
        if ".git" in path.parts:
            continue
        if path.is_file() and path.name != Path(__file__).name:
            replace_in_file(path, replacements)

    # Rename files and folders
    for path in sorted(root.rglob("*"), reverse=True):
        new_name = path.name
        for old, new in replacements.items():
            new_name = new_name.replace(old, new)

        if new_name != path.name:
            path.rename(path.with_name(new_name))

    print("\n✔ Plugin successfully initialized")

    # Optional local commit
    if (root / ".git").exists():
        print("\nCreating initial commit...")
        subprocess.run(["git", "add", "."], cwd=root, check=True)
        subprocess.run(
            ["git", "commit", "-m", f"Initialize nptool target plugin {class_name}"],
            cwd=root,
            check=True,
        )
        subprocess.run(
            ["git", "pull", "--rebase", "origin"],
            cwd=root,
            check=True,
        )
        
        print("Pushing to fork (origin)...")
        subprocess.run(
            ["git", "push", "origin", "HEAD"],
            cwd=root,
            check=True,
        )

if __name__ == "__main__":
    main()
