# Copyright Zero One Star. All rights reserved.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# https://www.apache.org/licenses/LICENSE-2.0
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

from pathlib import Path
import argparse, base64, concurrent.futures, json, os, re, secrets, shutil, socket, subprocess, sys, tempfile, time
from urllib import request, error, parse

parser = argparse.ArgumentParser(description='Four-endpoint acceptance test using an isolated MySQL 8.0 instance.')
parser.add_argument('--server-exe', required=True)
parser.add_argument('--mysql-home', required=True)
parser.add_argument('--openssl', default='openssl')
parser.add_argument('--repo', default=str(Path(__file__).resolve().parents[2]))
parser.add_argument('--work-dir', default=tempfile.gettempdir())
parser.add_argument('--probe', action='store_true', help='Reproduce the three reviewed defects only after the original checks.')
options = parser.parse_args()
workspace = Path(options.work_dir).resolve()
repo = Path(options.repo).resolve()
server_exe = Path(options.server_exe).resolve()
bin_dir = server_exe.parent
mysql = Path(options.mysql_home).resolve()
openssl = options.openssl
if os.name != 'nt':
    parser.error('This test runner currently supports Windows and MySQL 8.0.')
for executable in [server_exe, mysql/'bin/mysqld.exe', mysql/'bin/mysql.exe', mysql/'bin/mysqladmin.exe']:
    if not executable.is_file():
        parser.error('Executable not found: ' + str(executable))

temp = Path(tempfile.mkdtemp(prefix='http-qa-', dir=str(workspace)))
db_data = temp / 'mysql'
password = secrets.token_hex(20)
def free_port():
    with socket.socket() as s:
        s.bind(('127.0.0.1',0))
        return s.getsockname()[1]
db_port, api_port = free_port(), free_port()
admin_file = temp / 'client.cnf'
admin_file.write_text('[client]\nhost=127.0.0.1\nuser=root\nport={}\npassword={}\n'.format(db_port,password))
startup = temp / 'first.sql'
startup.write_text("ALTER USER 'root'@'localhost' IDENTIFIED WITH mysql_native_password BY '{}';\n".format(password))
def sql(query, database=False):
    args = [str(mysql/'bin/mysql.exe'), '--defaults-file='+str(admin_file),'--default-character-set=utf8mb4','--batch','--skip-column-names']
    if database: args.append('platform_qa')
    proc=subprocess.run(args,input=query.encode('utf-8'),stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    if proc.returncode: raise RuntimeError(proc.stderr.decode('utf-8','replace')[:380])
    return proc.stdout.decode('utf-8').strip()
def wait_for(action, process):
    reason = ''
    for attempt in range(60):
        if process.poll() is not None: raise RuntimeError('Child exited with '+str(process.returncode))
        try:
            action()
            return
        except Exception as exc: reason=str(exc)
        time.sleep(.25)
    raise RuntimeError(reason)
def token(enterprise=1, role=1):
    encode=lambda b:base64.urlsafe_b64encode(b).rstrip(b'=')
    now=int(time.time())
    claims=dict(iss='01xq',aud=['manager'],sub='QA Employee',iat=now,exp=now+300,id='11',enterpriseId=enterprise,userType=role,userTypeDesc='employee')
    body=encode(b'{"alg":"RS256","typ":"JWT"}')+b'.'+encode(json.dumps(claims).encode())
    sig=subprocess.run([openssl,'dgst','-sha256','-sign',str(temp/'test.key')],input=body,stdout=subprocess.PIPE,check=True).stdout
    return (body+b'.'+encode(sig)).decode()
checks=[]
def api(path,data=None,enterprise=1,role=1,raw=None):
    encoded=raw if raw is not None else (json.dumps(data).encode() if data is not None else None)
    req=request.Request('http://127.0.0.1:'+str(api_port)+path,data=encoded,headers={'Authorization':'Bearer '+token(enterprise,role),'Content-Type':'application/json'})
    try: res=request.urlopen(req,timeout=5)
    except error.HTTPError as exc: res=exc
    raw=res.read()
    try: body=json.loads(raw.decode('utf-8'))
    except (UnicodeDecodeError,ValueError): body=raw.decode('utf-8','replace')[:180]
    return res.getcode(),body
def check(label,path,expected=200,**options):
    status,body=api(path,**options)
    if status==500:
        print(sql("SELECT MYSQL_ERRNO,MESSAGE_TEXT,LEFT(SQL_TEXT,140) FROM performance_schema.events_statements_history_long WHERE MYSQL_ERRNO>0 ORDER BY TIMER_END DESC LIMIT 5",True),flush=True)
        print(sql("SELECT LEFT(SQL_TEXT,160) FROM performance_schema.events_statements_history_long WHERE CURRENT_SCHEMA='platform_qa' AND SQL_TEXT IS NOT NULL ORDER BY TIMER_END DESC LIMIT 8",True),flush=True)
    assert status==expected,(label,status,expected,body)
    if expected==200: assert isinstance(body,dict) and body.get('code')==10000,(label,body)
    checks.append(label)
    return body.get('data') if isinstance(body,dict) else None
def page(query=''): return '/driver/query-all'+('?' + query if query else '')
app=None
server=None
try:
    common=[str(mysql/'bin/mysqld.exe'),'--no-defaults','--basedir='+str(mysql),'--datadir='+str(db_data)]
    subprocess.run(common+['--initialize-insecure','--log-error='+str(temp/'init.log')],check=True)
    server=subprocess.Popen(common+['--mysqlx=0','--port='+str(db_port),'--bind-address=127.0.0.1','--init-file='+str(startup),'--log-error='+str(temp/'mysql.log')],creationflags=0x08000000)
    wait_for(lambda: sql('SELECT 1'),server)
    sql("UPDATE performance_schema.setup_consumers SET enabled='YES' WHERE name='events_statements_history_long'")
    assert Path(sql('SELECT @@datadir')).resolve()==db_data.resolve()
    sql('CREATE DATABASE platform_qa CHARACTER SET utf8mb4')
    ddl=next((repo.parent/'documents').glob('02*/*/zo_tms.sql')).read_text(encoding='utf-8-sig')
    tables=['t_driver','t_driver_vehicle','t_driver_tax_register','t_driver_bank','t_vehicle','t_oa_enterprise','t_employee','t_bracket','t_dict_key','t_dict_value']
    sql('\n'.join(re.search(r'CREATE TABLE `'+t+r'` \(.*?\) ENGINE=.*?;',ddl,re.S).group() for t in tables), True)
    sql("""INSERT INTO t_oa_enterprise (enterprise_id,enterprise_name,unified_social_credit_code,contact,contact_phone,create_user_id,create_user_name) VALUES (1,'Enterprise A','A','QA','123',11,'QA'),(2,'Enterprise B','B','QA','123',11,'QA');
INSERT INTO t_vehicle (vehicle_id,enterprise_id,business_mode,vehicle_number,driving_license_attachment,create_user_id,create_user_name,create_user_type,create_user_type_desc) VALUES (21,1,1,'CAR-A','doc/a,doc/b',11,'QA',1,'employee'),(22,2,1,'CAR-B',NULL,12,'QB',1,'employee');
INSERT INTO t_employee(employee_id,login_name,login_pwd,actual_name,department_id,enterprise_id) VALUES (11,'qa','unused','QA Manager',1,1);
INSERT INTO t_dict_key(dict_key_id,key_code,key_name) VALUES (1,'BANK-TYPE','Banks');
INSERT INTO t_dict_value(dict_value_id,dict_key_id,value_code,value_name) VALUES (1,1,'BANK-A','Sample bank');""",True)
    sql("CREATE USER 'qa_api'@'localhost' IDENTIFIED WITH mysql_native_password BY '{}'; GRANT SELECT,INSERT,UPDATE ON platform_qa.* TO 'qa_api'@'localhost'".format(password))
    for name in ['zh-dict.yaml','conf','tpl','res','fonts']:
        src=bin_dir/name
        if src.is_dir(): shutil.copytree(str(src),str(temp/name))
        elif src.exists(): shutil.copy2(str(src),str(temp/name))
    subprocess.run([openssl,'genrsa','-out',str(temp/'test.key'),'2048'],check=True,stderr=subprocess.DEVNULL)
    subprocess.run([openssl,'rsa','-in',str(temp/'test.key'),'-pubout','-out',str(temp/'public.pem')],check=True,stderr=subprocess.DEVNULL)
    args=[str(server_exe),'sp='+str(api_port),'du=qa_api','dp='+password,'dh=127.0.0.1','dn=platform_qa','dP='+str(db_port),'dm=8']
    with open(str(temp/'api.log'),'wb') as output:
        app=subprocess.Popen(args,cwd=str(temp),stdout=output,stderr=output,creationflags=0x08000000)
    wait_for(lambda:socket.create_connection(('127.0.0.1',api_port),timeout=.5).close(),app)
    empty=check('empty page',page())
    assert empty['total']==0 and empty['rows']==[]
    form=dict(driverName='Test Driver',telephone='13800000001',shorthandCode='D1',businessMode=1,managerId=11,birthday='2000-02-29',vehicleIdList=[21],taxRegister={'name':'Tax QA','phone':'123'},bankList=[{'bankType':'BANK-A','bankBranchName':'Sample','accountName':'QA','bankAccount':'010101','defaultFlag':True}])
    check('create with relations','/driver/add-driver',data=form)
    found=check('combined list filters',page('driverName=1380000&businessMode=1&birthdayStartTime=2000-02-29&birthdayEndTime=2000-02-29&pageSize=1&pageIndex=1'))
    assert found['total']==1 and found['pages']==1 and len(found['rows'])==1
    item=found['rows'][0]
    driver_id=item['driverId']
    assert item['telephone']=='138****0001' and item['driverVehicleList'][0]['vehicleId']==21
    detail='/driver/query-by-id?driverId='+str(driver_id)
    data=check('driver detail',detail)
    assert data['telephone']==form['telephone'] and data['taxRegister']['name']=='Tax QA' and data['bankList'][0]['bankAccount']=='010101' and data['managerName']=='QA Manager' and data['enterpriseName']=='Enterprise A'
    vehicle=check('vehicle detail','/vehicle/query-by-id?vehicleId=21')
    assert [f['fileKey'] for f in vehicle['drivingLicenseAttachment']]==['doc/a','doc/b'] and vehicle['driverVehicleList'][0]['driverId']==driver_id
    after=check('beyond last page',page('pageIndex=2&pageSize=1'))
    assert after['total']==1 and after['rows']==[]
    for path in [page('pageIndex=0'),page('pageSize=101'),page('pageIndex=2x'),page('auditStatus=4'),page('birthdayStartTime=2023-02-29'),page('birthdayStartTime=2001-01-01&birthdayEndTime=2000-01-01'),'/vehicle/query-by-id?vehicleId=0','/driver/query-by-id?driverId=1x']:
        check('reject '+path,path,400)
    check('missing ID','/vehicle/query-by-id',400)
    check('missing mode','/driver/add-driver',400,data=dict(driverName='QA',telephone='13800000002',shorthandCode='Q'))
    check('length validation','/driver/add-driver',400,data=dict(form,remark='x'*141))
    check('null bank entry','/driver/add-driver',400,data=dict(form,bankList=[None]))
    check('invalid birthday','/driver/add-driver',400,data=dict(form,birthday='2023-02-29'))
    check('employee-only write','/driver/add-driver',403,data=form,role=2)
    check('unknown manager','/driver/add-driver',400,data=dict(form,managerId=999,telephone='13800000002'))
    assert check('tenant-scoped list',page(),enterprise=2)['total']==0
    assert check('zero means no status filter',page('status=0&businessMode=0&auditStatus=0'))['total']==1
    assert check('no filter match',page('keyWords=unknown'))['total']==0
    check('duplicate phone','/driver/add-driver',409,data=form)
    check('missing driver','/driver/query-by-id?driverId=1',404)
    check('other enterprise driver',detail,404,enterprise=2)
    check('other enterprise vehicle','/vehicle/query-by-id?vehicleId=22',404)
    check('non-employee role',page(),403,role=2)
    for name,updates in [('foreign vehicle',{'vehicleIdList':[21,22]}),('unknown bank',{'bankList':[dict(form['bankList'][0],bankType='UNKNOWN')]}),('missing name',{'driverName':' '}),('duplicate binding',{'vehicleIdList':[21,21]})]:
        check(name,'/driver/add-driver',400,data=dict(form,telephone='13800000002',**updates))
    assert sql('SELECT (SELECT COUNT(*) FROM t_driver),(SELECT COUNT(*) FROM t_driver_vehicle),(SELECT COUNT(*) FROM t_driver_tax_register),(SELECT COUNT(*) FROM t_driver_bank)',True)=='1\t1\t1\t1'
    checks.append('rollback verified across four tables')
    simple=dict(driverName='Other',businessMode=1,shorthandCode='QA',telephone='13800000003')
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        statuses=sorted(pool.map(lambda _: api('/driver/add-driver',data=simple)[0],range(2)))
    assert statuses==[200,409],statuses
    checks.append('concurrent duplicate')
    sql('UPDATE t_driver SET deleted_flag=1 WHERE driver_id='+str(driver_id),True)
    check('soft deleted driver',detail,404)
    probes = [
        ('reversed timestamp', dict(data=dict(simple, telephone='13800000010', validPeriodFrom='2026-12-01 18:00:00', validPeriodTo='2026-12-01 09:00:00')), 400),
        ('invalid license class', dict(data=dict(simple, telephone='13800000011', vehicleClass=99)), 400),
        ('unavailable enterprise', dict(data=simple, enterprise=999), 403),
    ]
    if options.probe:
        observations = [(label, api('/driver/add-driver', **arguments)[0], expected) for label, arguments, expected in probes]
        print('Regression observations (name, actual HTTP, expected HTTP):', observations, flush=True)
        assert all(actual == expected for _,actual,expected in observations), observations
    for label, arguments, expected in probes:
        check(label, '/driver/add-driver', expected, **arguments)
    for label, raw in [('null body', b'null'), ('empty body', b''), ('whitespace body', b'  '), ('malformed JSON', b'{'), ('wrong body type', b'[]'), ('trailing content', json.dumps(simple).encode()+b' true')]:
        check(label, '/driver/add-driver', 400, raw=raw)
    for label, updates in [
        ('license class zero', {'vehicleClass':0}), ('license class negative', {'vehicleClass':-1}),
        ('invalid gender', {'gender':2}), ('null vehicle ID', {'vehicleIdList':[None]}),
        ('negative vehicle ID', {'vehicleIdList':[-1]}), ('multiple default banks', {'bankList':form['bankList']*2}),
        ('too many bank cards', {'bankList':form['bankList']*51}),
        ('tax field length', {'taxRegister':{'name':'x'*51}}),
        ('long driver name', {'driverName':'x'*101}),
        ('mixed timestamp order', {'validPeriodFrom':'2026-12-01T18:00:00','validPeriodTo':'2026-12-01 09:00:00'}),
        ('date before timestamp', {'idCardEffectiveStartDate':'2026-12-01 18:00:00','idCardEffectiveEndDate':'2026-12-01'}),
        ('qualification timestamp order', {'qualificationCertificateStartDate':'2026-12-01 18:00:00','qualificationCertificateEndDate':'2026-12-01 09:00:00'}),
    ]:
        check(label, '/driver/add-driver', 400, data=dict(simple, telephone='13800000012', **updates))
    for query in ['pageSize=0','pageIndex=9223372036854775808','pageIndex=-1','businessMode=4','status=3','createUserType=4','deletedFlag=true','birthdayStartTime=2026-02-30']:
        check('query validation '+query, page(query), 400)
    assert check('maximum page number', page('pageIndex=9223372036854775807'))['rows']==[]
    assert check('SQL input remains literal',page('keyWords='+parse.quote("' OR 1=1 --")))['total']==0
    check('non-employee driver detail', '/driver/query-by-id?driverId='+str(driver_id), 403, role=2)
    check('non-employee vehicle detail', '/vehicle/query-by-id?vehicleId=21', 403, role=2)
    check('missing driver ID', '/driver/query-by-id', 400)
    check('invalid vehicle ID', '/vehicle/query-by-id?vehicleId=1x', 400)
    check('missing vehicle', '/vehicle/query-by-id?vehicleId=999', 404)
    sql('UPDATE t_oa_enterprise SET deleted_flag=1 WHERE enterprise_id=2',True)
    check('deleted enterprise write', '/driver/add-driver', 403, data=simple, enterprise=2)
    sql('UPDATE t_oa_enterprise SET deleted_flag=0 WHERE enterprise_id=2',True)
    sql('UPDATE t_vehicle SET deleted_flag=1 WHERE vehicle_id=21',True)
    check('deleted vehicle detail','/vehicle/query-by-id?vehicleId=21',404)
    check('deleted vehicle binding','/driver/add-driver',400,data=dict(form,telephone='13800000012'))
    sql('UPDATE t_vehicle SET deleted_flag=0 WHERE vehicle_id=21',True)

    full=dict(form, telephone='13800000020', driverName='\u6d4b\u8bd5\u53f8\u673a',
        drivingLicense='110101199001011234', drivingLicenseNo='DL-1', vehicleClass=11, gender=0,
        emergencyContactName='Emergency', emergencyContactPhone='13900000000',homeAddress='Address',photo='driver/photo',
        national='Nation',idCardFrontPic='id/front',idCardBackPic='id/back',issue='Issuer',idCardEndlessFlag=False,
        idCardEffectiveStartDate='2026-12-01T09:00:00',idCardEffectiveEndDate='2026-12-01 18:00:00',
        drivingLicenseFrontPic='license/front',drivingLicenseBackPic='license/back',licenseFirstGetDate='2020-01-01',
        validPeriodFrom='2026-12-01 09:00:00',validPeriodTo='2026-12-01T18:00:00',drivingLicenseEndlessFlag=False,
        issuingOrganizations='Issuer',qualificationCertificatePic='qualification/pic',qualificationCertificate='Q-1',
        qualificationCertificateStartDate='2026-01-01',qualificationCertificateEndDate='2027-01-01',remark='Round trip',
        taxRegister=dict(name='Tax QA',idCard='ID-1',phone='123',address='Tax address',idCardFrontAttachment='tax/front'))
    check('full field create','/driver/add-driver',data=full)
    listed=check('full field list',page('driverName=13800000020'))['rows'][0]
    assert listed['driverName']=='\u6d4b*\u673a' and listed['telephone']=='138****0020' and listed['drivingLicense']=='****1234'
    actual=check('full field detail','/driver/query-by-id?driverId='+str(listed['driverId']))
    date_fields={'birthday','licenseFirstGetDate','idCardEffectiveStartDate','idCardEffectiveEndDate','validPeriodFrom','validPeriodTo','qualificationCertificateStartDate','qualificationCertificateEndDate'}
    for key,value in full.items():
        if key=='vehicleIdList':
            assert [v['vehicleId'] for v in actual['driverVehicleList']]==value
        elif key=='bankList':
            for field,value in value[0].items(): assert actual[key][0][field]==value,(key,field)
        elif key=='taxRegister':
            for field,value in value.items(): assert actual[key][field]==value,(key,field)
        else:
            if key in date_fields: value=value.replace('T',' ') + (' 00:00:00' if len(value)==10 else '')
            assert actual[key]==value,(key,actual[key],value)
    checks.append('all supplied driver fields round trip')
    for query in ['businessMode=1','status=1','auditStatus=1','createUserType=1','drivingLicense=1234','shorthandCode=D1','birthdayStartTime=2000-02-29&birthdayEndTime=2000-02-29','idCardStartTime=2026-12-01&idCardEndTime=2026-12-01']:
        assert check('matching filter '+query,page('driverName=13800000020&'+query))['total']==1
    assert check('nonmatching business mode',page('driverName=13800000020&businessMode=2'))['total']==0

    counts_query='SELECT (SELECT COUNT(*) FROM t_driver),(SELECT COUNT(*) FROM t_driver_vehicle),(SELECT COUNT(*) FROM t_driver_bank),(SELECT COUNT(*) FROM t_driver_tax_register)'
    before=sql(counts_query,True)
    sql("CREATE TRIGGER qa_reject_tax BEFORE INSERT ON t_driver_tax_register FOR EACH ROW SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='QA forced failure'",True)
    try:
        check('database error rolls back after related inserts','/driver/add-driver',500,data=dict(form,telephone='13800000030'))
        assert sql(counts_query,True)==before
    finally:
        sql('DROP TRIGGER qa_reject_tax',True)
    check('connection reusable after rollback','/driver/add-driver',data=dict(form,telephone='13800000030'))
    print('PASS {} checks: {}'.format(len(checks),', '.join(checks)),flush=True)
finally:
    if app and app.poll() is None:
        app.terminate()
        app.wait(timeout=8)
    if server and server.poll() is None:
        subprocess.run([str(mysql/'bin/mysqladmin.exe'),'--defaults-file='+str(admin_file),'shutdown'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        server.wait(timeout=20)
    for name in ['client.cnf','first.sql','test.key']:
        target=temp/name
        if target.exists(): target.unlink()
    shutil.rmtree(str(temp))
    print('Temporary database and test credentials removed.',flush=True)
