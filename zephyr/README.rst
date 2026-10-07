.. _RtceslREADME:
.. NXP RTCESL module

###################################
NXP RTCESL library for Zephyr
###################################

.. contents::
   :local:
   :depth: 2


*****************************************
NXP RTCESL library environment setup
*****************************************

The Real-Time Control Embedded Software Libraries (RTCESL) are optimized math and
control algorithms (MLIB, GFLIB, GMCLIB, GDFLIB, AMCLIB, PCLIB) for real-time
control applications such as motor control and power conversion. They are
delivered as headers and pre-built static libraries. This Zephyr module contains
**no samples**; see the ``motor_control`` module for a reference application.

Follow these steps to set up a development environment on your machine.

#. If you haven't already, please follow
   `this guide <https://docs.zephyrproject.org/latest/develop/getting_started/index.html>`_
   to set up a Zephyr development environment and its dependencies first.

#. Get the RTCESL module. You can pick either of the options listed below.

    * **Freestanding RTCESL module** - pulls in only the dependencies it needs
      including Zephyr itself. Run::

            west init -m <rtcesl_repository_url> --mr <rtcesl_revision_or_branch> <folder_name>
            cd <folder_name>
            west update

    * **Included RTCESL module** - if you already have your Zephyr environment set up.

        * To include the RTCESL module, add the following entry to a Zephyr submanifest
          or to your project's ``west.yml`` manifest:

            .. code-block:: yaml

               manifest:
                 projects:
                   - name: rtcesl
                     url: <rtcesl_repository_url>
                     revision: <rtcesl_revision_or_branch>
                     path: modules/rtcesl

        * Now west recognizes ``rtcesl`` as a module and will include its Kconfig and
          CMakeLists.txt in the build system.

        * Then update the module::

            west update rtcesl

#. Use the RTCESL module in your application.

    * Enable the RTCESL module in your Zephyr project ``prj.conf`` file::

        CONFIG_RTCESL=y
        CONFIG_FPU=y

      ``CONFIG_FPU=y`` is required for the floating-point core variants
      (Cortex-M4F, M7F, M33F). Cortex-M4 and M7 without FPU are not supported.

    * The module selects the library variant (GCC compatible ``MCUX`` build)
      automatically from the CPU configuration:

      - ``CONFIG_CPU_CORTEX_M33`` + FPU - ``CM33F_RTCESL_4.8.1_MCUX``
      - ``CONFIG_CPU_CORTEX_M33`` without FPU - ``CM33NODSP_RTCESL_4.8.1_MCUX``
      - ``CONFIG_CPU_CORTEX_M4`` + FPU - ``CM4F_RTCESL_4.8.1_MCUX``
      - ``CONFIG_CPU_CORTEX_M7`` + FPU - ``CM7F_RTCESL_4.8.1_MCUX``
      - ``CONFIG_CPU_CORTEX_M85`` - ``CM85F_RTCESL_4.9.0_MCUX``
      - ``CONFIG_CPU_CORTEX_M23`` - ``CM23_RTCESL_4.9.1_MCUX``
      - ``CONFIG_CPU_CORTEX_M0`` / ``CONFIG_CPU_CORTEX_M0PLUS`` - ``CM0_RTCESL_4.9_MCUX``

    * The module adds the ``Include`` directory of every library to the global include
      path and links the ``lib<NAME>.a`` archives inside a
      ``-Wl,--start-group`` / ``-Wl,--end-group`` block, so cross-library references
      resolve regardless of archive order. Include the headers in your application::

        #include "mlib.h"
        #include "gflib.h"
        #include "gmclib.h"
        #include "gdflib.h"
        #include "amclib.h"
        #include "pclib.h"

    * Library user guides are linked from the ``README.md`` in the repository root and
      available at https://www.nxp.com/rtcesl.

*****************************
Build and run an application
*****************************

No sample is shipped with this module. The best usage example is the PMSM motor
control sample in the ``motor_control`` module, which selects ``CONFIG_RTCESL``
automatically::

    west build -p -b frdm_mcxn947/mcxn947/cpu0 modules/motor_control/zephyr/samples/pmsm_enc
    west flash

See Zephyr's
`Building, Flashing and Debugging <https://docs.zephyrproject.org/latest/develop/west/build-flash-debug.html>`_
guide if you aren't familiar with it yet.

.. note::
   All paths are relative to the workspace root (where ``west.yml`` is located).

****************
Folder structure
****************
::

    rtcesl/
    ├── CM0_RTCESL_4.9_MCUX/           Libraries and headers per core (also _IAR, _KEIL
    ├── CM23_RTCESL_4.9.1_MCUX/        variants, which are not used by this module).
    ├── CM33F_RTCESL_4.8.1_MCUX/       Each contains AMCLIB, GDFLIB, GFLIB, GMCLIB,
    ├── CM33NODSP_RTCESL_4.8.1_MCUX/   MLIB and PCLIB with Include/ and lib<NAME>.a.
    ├── CM4F_RTCESL_4.8.1_MCUX/
    ├── CM7F_RTCESL_4.8.1_MCUX/
    ├── CM85F_RTCESL_4.9.0_MCUX/
    ├── ...
    └── zephyr/                        All Zephyr related files.
        ├── module.yml                 Defines module name, CMake and Kconfig locations.
        ├── CMakeLists.txt             Defines module's build process.
        ├── Kconfig                    Defines module's configuration (CONFIG_RTCESL).
        └── README.rst                 This file.
