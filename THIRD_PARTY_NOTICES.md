# Third-party notices

IntroVert Engine source is distributed under the MIT license in `LICENSE`. Third-party components retain their own license terms and copyright notices; this file does not relicense those components.

| Component | Source and license | Role |
| --- | --- | --- |
| Dear ImGui 1.91.9b | [MIT — upstream license](https://github.com/ocornut/imgui/blob/v1.91.9b/LICENSE.txt) | GUI source and backend implementation |
| GLAD 2.0.8 | [MIT generator and Khronos specification/header terms — upstream license](https://github.com/Dav1dde/glad/blob/v2.0.8/LICENSE) | Generates the OpenGL loader; generated files carry their own SPDX license notices |
| Jinja2 3.1.6 | [BSD-3-Clause — upstream license](https://github.com/pallets/jinja/blob/3.1.6/LICENSE.txt) | Build-time template engine |
| MarkupSafe 3.0.2 | [BSD-3-Clause — upstream license](https://github.com/pallets/markupsafe/blob/3.0.2/LICENSE.txt) | Build-time Jinja2 dependency |

The dependency versions are fixed in `CMakeLists.txt` and `requirements-build.txt`. They are fetched from upstream sources, not copied from an installed machine. The old checked-in GLAD generated source is superseded by reproducible GLAD generation; the upstream license notices must accompany any redistribution of generated code. Keep the corresponding upstream license texts and notices if distributing a binary or vendoring source.

Win32 and the native OpenGL system library are supplied by Windows and are not redistributed by this repository.
