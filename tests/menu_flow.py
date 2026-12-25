import datetime,json,pathlib,subprocess
root=pathlib.Path(__file__).resolve().parent.parent
today=datetime.date.today()
date=lambda days:(today+datetime.timedelta(days=days)).strftime('%d/%m/%Y')
steps=[]
def add(*lines):steps.extend(str(x) for x in lines)
# Real executable: login, patient registration/search/update.
add(1,'admin','123456','',1,1,'060101-00-0000','Demo Patient',20,'F','0100000000','None','')
add(2,'060101-00-0000',0,4,'060101-00-0000',5,'0190000000','',6)
# Book, inspect, reschedule, cancel; inspect today's queue and call a seeded patient.
add(2,1,1006,date(1),1,1,'',2,1,date(1),'')
add(4,5006,date(2),2,'',3,5006,1,'',5,1,'',6,1,1,'',0)
# Complete called patient's visit and prescribe demo inventory.
add(3,1,1001,101,'Demo diagnosis',date(0),'None','')
add(3,7006,0,3001,5,'N','',2,1001,0)
# Inventory creation, stock update, search, delete unused item, warnings, expiry and follow-up.
add(6,'Demo Inventory Item',20,1.25,date(365),'',5,3006,10,'',7,3006,0)
add(8,3006,'Y','',9,0,10,0,11,0,12)
# Bill, insufficient cash, successful cash, duplicate-payment rejection, receipt and reports.
add(4,1,1001,'N','',2,4001,1,'C','',2,4001,50,'C','')
add(2,4001,50,'C','',4,4001,0,3,4001,0,5,date(0),0)
for report in range(1,5):add(6,report,0)
add(0,5,'',3)
text='\n'.join(steps)+'\n'
(root/'build'/'menu-input.txt').write_text(text,encoding='utf-8')
log=root/'build'/'menu-flow.log'
with log.open('w',encoding='utf-8') as output:
    try:
        p=subprocess.run([str(root/'build'/'ClinicManagement.exe')],input=text,cwd=root,text=True,stdout=output,stderr=subprocess.STDOUT,timeout=12)
        status=p.returncode
    except subprocess.TimeoutExpired:status='timeout'
content=log.read_text(encoding='utf-8',errors='replace')
markers=['Login successful','Patient registered successfully','Phone number updated successfully',
 'APPOINTMENT BOOKED SUCCESSFULLY','APPOINTMENT RESCHEDULED','Appointment cancelled successfully',
 'NEXT PATIENT','Consultation recorded successfully','Medicine prescribed successfully',
 'Medicine stock updated successfully','Medicine deleted successfully','Bill generated successfully',
 'Insufficient payment','Payment successful','Duplicate payment rejected','CLINIC RECEIPT',
 'DAILY REVENUE REPORT','DISEASE STATISTICS REPORT','DOCTOR WORKLOAD REPORT',
 'REVENUE SUMMARY REPORT','MEDICINE USAGE REPORT','Goodbye!']
checks={marker:marker in content for marker in markers}
result=dict(exit=status,passed=status==0 and all(checks.values()),markers=checks)
(root/'build'/'menu-results.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
print(json.dumps(result,indent=2))
if not result['passed']: print(content[-2500:])
raise SystemExit(0 if result['passed'] else 1)

