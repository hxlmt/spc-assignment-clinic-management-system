import pathlib,subprocess,json
root=pathlib.Path(__file__).resolve().parent.parent
scenarios=['duplicate-bill','cash-rounding','latest-consultation','unpaid-revenue','expired-stock','seed-dates','queue-status','billed-prescription','missing-price','prescription-expiry','appointment-changes','inventory-management','staff-registration','payment-validation','flow']
results=[]
for scenario in scenarios:
    try:
        p=subprocess.run([str(root/'build'/'integration_tests.exe'),scenario],cwd=root,capture_output=True,text=True,encoding='utf-8',errors='replace',timeout=12)
        (root/'build'/(scenario+'.log')).write_text(p.stdout+'\nSTDERR:\n'+p.stderr,encoding='utf-8')
        results.append(dict(scenario=scenario,passed=p.returncode==0,exit=p.returncode,detail=p.stderr.strip()))
    except subprocess.TimeoutExpired:
        results.append(dict(scenario=scenario,passed=False,detail='Timed out'))
(root/'build'/'test-results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
print(json.dumps(results,indent=2))
raise SystemExit(0 if all(x['passed'] for x in results) else 1)

