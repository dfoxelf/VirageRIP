# VirageRIP development

- Keep the PAPPL interface, Epson RIP, and browser manager shared by Windows,
  macOS, and Linux. Isolate integration with the host's printer list, service
  lifecycle, and packaging where the platforms differ.
- Write the product in C. Temporary development tools may use scripts.
  Remove Python sources and build or CI dependencies before the official launch.
- Use `docs/style/STYLE_GUIDE_RU.txt` and `docs/style/style-tokens.json` for VirageRIP's
  navy and orange design and typography. Browser pages and HTML documentation
  share the theme in `web/virage.css` and follow the user's color scheme.
  Supply a light and dark brand banner for the GitHub README.
  Use the approved Inno Setup ribbons as the README banner artwork. Preserve
  the upper and lower bands and the shaded orange ribbon with smooth edges.
- Keep reference captures, private research, credentials, and build outputs
  outside the public source tree. Preserve authorship and licenses when
  bringing in existing code or artwork.
- Report hosted build, local IPP printing, and physical printer validation
  separately. A passing build is only evidence for the checks it ran.
