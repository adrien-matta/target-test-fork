# nptoolv4 Target Plugin Template

This repository provides a **ready-to-use template** to create a new **target plugin** for **nptoolv4**.

It is designed to:

* be forked by users,
* automatically generate a valid plugin structure,
* serve as a **reference template** validated by the nptool CI.

---

## 🚀 Quick start

### 1️⃣ Fork the repository

Click **Fork** on this repository to create your own copy.

---

## 🧠 Naming rules

The generator derives everything from **one single name**.

| Input       | Plugin name | C++ class name |
| ----------- | ----------- | -------------- |
| `my-target` | `my-target` | `MyTarget`     |
| `MyTarget`  | `my-target` | `MyTarget`     |

---

### 2️⃣ Clone your fork

```bash
git clone https://gitlab.in2p3.fr/<your-username>/my-target-plugin.git
cd my-target-plugin
```

---

### 3️⃣ Generate your plugin

Run the generator script:

```bash
python3 utility/generate.py my-target-name
```

or equivalently:

```bash
python3 utility/generate.py MyTargetName
```

Both forms are accepted.

The script will ask you for:

* a short description of your plugin,
* author name (default: git configuration),
* author email (default: git configuration),
* associated groups (optional).

---

### 4️⃣ Start coding 🎉

Your repository is now a **fully initialized nptool target plugin**:

* files and classes have been renamed,
* metadata has been updated,
* `plugin.yaml` points to **your fork**,
* the template tokens have been replaced.

You can now implement your target logic and commit your work.

---

## 📦 Repository structure

After generation, the repository follows this structure:

```
.
├── CMakeLists.txt
├── plugin.yaml
├── src/
│   ├── CMakeLists.txt
│   ├── NPG4MyTarget.cxx
│   ├── NPG4MyTarget.h
│   ├── NPMyTarget.cxx
│   └── NPMyTarget.h
└── utility/
    └── generate.py
```

The `utility/` directory is **not part of the plugin itself** and is only used during initialization.

---

## 🧾 `plugin.yaml`

The file `plugin.yaml` is automatically updated with:

* plugin name and token,
* repository URL (your fork),
* author and email,
* description,
* associated groups.

Example after generation:

```yaml
Package:
  name: my-target
  type: target
  groups: TARGET
  url: https://gitlab.in2p3.fr/username/my-target
  version: 0.1
  author: Your Name
  mail: your.email@institute.fr
  description: Example target plugin
  dependencies: root, geant4

Plugin:
  token: my-target
  library: NPMyTarget
```

---

## ⚠️ Important notes

* **Do not rename template tokens manually**
  The generator relies on explicit placeholders such as:

  * `target-template`
  * `TargetTemplate`
  * `TARGET_TEMPLATE_*`

* **Run the generator only once**
  After generation, this repository becomes a real plugin repository.

* **Do not push changes to the upstream template**
  Always work in your fork.

---

## 🤖 CI / automated usage

The generator can be used in CI environments:

```bash
python3 utility/generate.py DummyTarget <<EOF
Dummy target for CI
EOF
```

This ensures that template repositories remain buildable whenever nptool core changes.

---

## 📚 Extending this template

This template is part of a broader effort to standardize **nptoolv4 plugins**.

Similar templates exist (or will exist) for:

* detectors,
* reactions,
* other plugin types.

They all follow the same philosophy and tooling.

---

## 🧩 Support

If you encounter issues or have suggestions:

* open an issue on your fork,
* or contact the nptool maintainers.

Happy coding 🚀