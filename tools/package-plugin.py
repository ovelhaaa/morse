"""Build a flat release archive, verify every byte and reload the extracted module."""
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import zipfile

variant, source, host = sys.argv[1:]
windows = os.name == 'nt'
platform = 'Windows' if windows else 'Linux'
module = 'x86_64-win/MORSE.vst3' if windows else 'x86_64-linux/MORSE.so'
bundle = Path(source)
version = os.environ['MORSE_PLUGIN_VERSION']
dest = Path('dist-vst3')
dest.mkdir(exist_ok=True)
archive = dest / f'MORSE-v{version}-{platform}-x64-{variant}.zip'
files = {}
for path in bundle.rglob('*'):
    if path.is_file():
        rel = path.relative_to(bundle).as_posix()
        if rel not in ('Contents/' + module, 'desktop.ini', 'PlugIn.ico') and not rel.startswith('Contents/Resources/'):
            raise ValueError(f'Unexpected bundle member {rel}')
        if path.suffix.lower() in ('.dll', '.pdb', '.obj', '.lib', '.exe', '.cpp', '.h', '.a'):
            raise ValueError(path)
        files['MORSE.vst3/' + rel] = path.read_bytes()
for required in ('Contents/' + module, 'Contents/Resources/moduleinfo.json'):
    if not files.get('MORSE.vst3/' + required):
        raise ValueError(required)
files['THIRD_PARTY_NOTICES.md'] = Path('THIRD_PARTY_NOTICES.md').read_bytes()
files['notices/VST3_SDK_LICENSE.txt'] = Path('vst3sdk/LICENSE.txt').read_bytes()
if variant == 'GUI':
    files['notices/VSTGUI_LICENSE.txt'] = Path('vst3sdk/vstgui4/LICENSE').read_bytes()
files['VERSION.txt'] = (f'MORSE {version} experimental {platform} x64 {variant}\n'
                        f'{os.environ["GITHUB_SHA"]}\nSDK {os.environ["MORSE_VST3_SDK_TAG"]}\n').encode()
files['INSTALL_PT_BR.txt'] = Path('docs/REAPER_QUICKSTART_PT_BR.md').read_bytes()
files['INSTALL_EN.txt'] = Path('docs/REAPER_QUICKSTART.md').read_bytes()
midi_guide = Path('docs/MORSE_MIDI_PT_BR.md')
if midi_guide.exists():
    files['MIDI_GUIDE_PT_BR.txt'] = midi_guide.read_bytes()
reaper_test_guide = Path('docs/M3_2_1_REAPER_TEST_GUIDE.md')
if reaper_test_guide.exists():
    files['REAPER_TEST_GUIDE_PT_BR.txt'] = reaper_test_guide.read_bytes()
with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED) as out:
    for name, data in sorted(files.items()):
        out.writestr(name, data)
with tempfile.TemporaryDirectory() as tmp, zipfile.ZipFile(archive) as inp:
    if sorted(inp.namelist()) != sorted(files):
        raise ValueError('Archive inventory mismatch')
    inp.extractall(tmp)
    for name, data in files.items():
        if (Path(tmp) / name).read_bytes() != data:
            raise ValueError(name)
    subprocess.run([host, str(Path(tmp) / 'MORSE.vst3/Contents' / module)], check=True)
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
archive.with_suffix('.zip.sha256').write_text(f'{digest}  {archive.name}\n', encoding='ascii')
print(archive, archive.stat().st_size, digest)
