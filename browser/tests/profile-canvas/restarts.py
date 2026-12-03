"""Run inside the VPN container with a packaged native build mounted read-only.

BINARY=/opt/patched/camoufox-bin python /src/browser/tests/profile-canvas/restarts.py
Uses /data and /results. Does not change the original profiles.
"""
import base64
import copy
import hashlib
import json
import os
import secrets
from pathlib import Path
from camoufox.sync_api import Camoufox

binary = Path(os.environ['BINARY']).resolve()
properties = json.loads((binary.parent/'properties.json').read_text())
assert any(x['property']=='profileCanvas:seed' and not x.get('removed') for x in properties), 'Patched browser required'
root=Path('/data'); results=Path('/results'); saved=json.loads((root/'launch-options.json').read_text())
identity=root/'canvas-identity.json'
if not identity.exists():
    with identity.open('x') as f:
        json.dump({'algorithm':1,'seeds':{k:secrets.randbelow(0xffffffff)+1 for k in ['a','b']}},f)
    identity.chmod(0o600)
seeds=json.loads(identity.read_text())['seeds']
assert seeds['a']!=seeds['b']
report={}
for profile,seed in seeds.items():
    report[profile]=[]
    for launch in range(3):
        opts=copy.deepcopy(saved);opts['executable_path']=str(binary)
        opts['user_data_dir']=str(root/('native-'+profile))
        env=opts['env'];keys=sorted([k for k in env if k.startswith('CAMOU_CONFIG_')],key=lambda k:int(k.rsplit('_',1)[1]))
        config=json.loads(''.join(env.pop(k) for k in keys));config['profileCanvas:seed']=seed
        encoded=json.dumps(config)
        for i in range(0,len(encoded),30000):env[f'CAMOU_CONFIG_{i//30000+1}']=encoded[i:i+30000]
        opts.setdefault('firefox_user_prefs',{})['privacy.baselineFingerprintingProtection.overrides']='-EfficientCanvasRandomization'
        with Camoufox(persistent_context=True,from_options=opts) as context:
            page=context.pages[0] if context.pages else context.new_page()
            page.goto('https://browserleaks.com/canvas',wait_until='domcontentloaded')
            page.wait_for_function('document.querySelector("#canvas-img img")?.src.startsWith("data:image/png")')
            raw=base64.b64decode(page.locator('#canvas-img img').get_attribute('src').split(',',1)[1])
            report[profile].append(hashlib.sha256(raw).hexdigest())
            page.screenshot(path=str(results/f'native-{profile}-{launch}.png'),full_page=True)
        (results/'native-restarts.json').write_text(json.dumps(report,indent=2))
assert all(len(set(v))==1 for v in report.values()), 'Signature drift across launches'
assert report['a'][0]!=report['b'][0], 'Profiles collided'
print('PASS: A/B distinct, each stable across three launches')
