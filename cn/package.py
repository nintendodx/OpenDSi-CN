from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from hashlib import sha256

out = Path('dist/OpenDSi-CN-v0.5.8-cn.10-rc3.zip')
with ZipFile(out, 'w', ZIP_DEFLATED) as archive:
    archive.write('src/OpenDSi.nds', 'OpenDSi-CN10-RC3.nds')
    archive.write('dist/OpenDSi/round.cnf', 'OpenDSi/round.cnf')
    for name in ['LICENSE', 'THIRD_PARTY_LICENSES.txt', 'cn/ChillRound-OFL.txt', 'cn/CJK-LICENSE.txt', 'README.md']:
        archive.write(name, 'OpenDSi/CN10/' + Path(name).name)
with ZipFile(out) as archive:
    assert archive.testzip() is None
print(sha256(out.read_bytes()).hexdigest(), out.name)
