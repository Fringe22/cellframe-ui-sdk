/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

/**
 * @brief Central command registration class
 *
 * Explicitly registers all commands in both DapWorkerFactory and CommandRegistry.
 * This guarantees deterministic registration order regardless of
 * static initialization order across translation units.
 *
 * Call DapCommandRegistrar::registerAllCommands() once during application startup,
 * after CommandRouter is initialized.
 */
class DapCommandRegistrar
{
public:
    DapCommandRegistrar() = default;
    static void registerAllCommands();
};
