<?php
// SPDX-License-Identifier: GPL-3.0-only
class OMVRpcServiceUgreenLedControl extends \OMV\Rpc\ServiceAbstract
{
    private const CONTROL = '/usr/sbin/ugreen-led-control';
    private const COMMANDS = ['day', 'night', 'off', 'restart'];
    public function getName() { return 'UgreenLedControl'; }
    public function initialize() {
        $this->registerMethod('enumerateStatus');
        $this->registerMethod('doCommand');
    }
    public function enumerateStatus($params, $context) {
        $this->validateMethodContext($context, ['role' => OMV_ROLE_ADMINISTRATOR]);
        if (!is_executable(self::CONTROL)) {
            throw new \OMV\Exception('LED controller unavailable.');
        }
        $lines = [];
        $code = 0;
        exec(escapeshellarg(self::CONTROL) . ' status 2>&1', $lines, $code);
        if ($code !== 0) {
            throw new \OMV\Exception('LED status failed: ' . implode(' ', $lines));
        }
        $records = [];
        foreach ($lines as $line) {
            if (preg_match('/^Mode:\s*(DAY|NIGHT|OFF)\s*$/', trim($line), $match)) {
                $records[] = ['name' => 'LED mode', 'state' => $match[1]];
            } elseif (preg_match('/^([a-zA-Z0-9@_.-]+\.service):\s*([a-zA-Z-]+)\s*$/', trim($line), $match)) {
                $records[] = ['name' => $match[1], 'state' => $match[2]];
            }
        }
        if (empty($records)) {
            throw new \OMV\Exception('Unexpected LED status output.');
        }
        return $records;
    }
    public function doCommand($params, $context) {
        $this->validateMethodContext($context, ['role' => OMV_ROLE_ADMINISTRATOR]);
        $this->validateMethodParams($params, 'rpc.ugreenledcontrol.command');
        $action = $params['command'];
        if (!in_array($action, self::COMMANDS, true) || !is_executable(self::CONTROL)) {
            throw new \OMV\Exception('Unsupported LED command or missing controller.');
        }
        return $this->execBgProc(function ($bgStatusFilename, $bgOutputFilename) use ($action) {
            $process = new \OMV\System\Process([self::CONTROL, $action]);
            $process->setRedirect2to1();
            $process->setQuiet(true);
            $output = '';
            $exitCode = $this->exec($process->getCommandLine(), $output, $bgOutputFilename);
            if ($exitCode !== 0) {
                throw new \OMV\Exception('LED action failed with exit status ' . $exitCode);
            }
            return $output;
        });
    }
}
