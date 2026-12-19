# Entorno de Desarrollo y Hardware

Documentación del entorno de software y especificaciones de hardware utilizadas para la compilación, ejecución y perfilado (*profiling*) del proyecto.

## Herramientas y Compiladores

| Herramienta | Versión |
| :--- | :--- |
| **OS / Kernel** | Ubuntu 24.04 LTS / Linux `7.0.0-31-generic` (x86_64) |
| **g++** | `13.3.0` (`Ubuntu 13.3.0-6ubuntu2~24.04.2`) |
| **CMake** | `3.28.3` |
| **Ninja** | `1.11.1` |
| **perf** | `7.0.14` |

## Especificaciones de Hardware

* **CPU:** Intel Core i9-10900KF @ 3.70 GHz (Turbo hasta 5.30 GHz) — 10 núcleos / 20 hilos (Arquitectura Comet Lake, x86_64)
* **Caché:**
  * **L1:** 640 KiB
  * **L2:** 2.5 MiB (2560 KiB)
  * **L3:** 20 MiB
* **Memoria RAM:** 32 GiB DDR4 @ 2667 MHz (4x 8 GiB A-DATA DDR4-3000, Dual Channel)
* **Almacenamiento:**
  * **Principal (OS/Proyecto):** NVMe ADATA FALCON 512 GB
  * **Secundario:** SSD SATA Kingston SA400S3 960 GB
* **GPU:** NVIDIA GeForce RTX 2070 SUPER (TU104)
* **Motherboard:** ASUS ROG STRIX Z490-F GAMING
