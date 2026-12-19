-- Change DataBase
USE `zo_tms`;
SET NAMES utf8mb4;
SET FOREIGN_KEY_CHECKS = 0;

INSERT INTO `t_oa_enterprise` VALUES 
(1,'零壹物流',NULL,'localhost:60001,localhost:60002,localhost:60003',0,1,NULL,'4029222124324',NULL,'零壹','13700000001',NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,'零运','','','',0,0,1,'管理员',NOW(),NOW());

INSERT INTO `t_department` VALUES 
(10,'零壹',NULL, 0,1,0,NOW(),NOW()),
(11,'客服',NULL,10,1,0,NOW(),NOW()),
(12,'调度',NULL,10,1,0,NOW(),NOW()),
(13,'财务',NULL,10,1,0,NOW(),NOW()),
(14,'销售',NULL,10,1,0,NOW(),NOW());

INSERT INTO `t_expire_reminder_time` VALUES 
(1,1,'{\"typeList\":[{\"days\":3,\"type\":1},{\"days\":3,\"type\":2},{\"days\":3,\"type\":3},{\"days\":3,\"type\":4},{\"days\":3,\"type\":5},{\"days\":3,\"type\":6},{\"days\":3,\"type\":7},{\"days\":3,\"type\":8},{\"days\":3,\"type\":9},{\"days\":3,\"type\":10},{\"days\":3,\"type\":11}]}',NOW(),NOW());

INSERT INTO `t_flow` VALUES 
(1,1,'运单调度审核','{\"configIdList\":[],\"handlerType\":1}',NULL,NOW(),NOW()),
(2,2,'油卡充值审核','{\"configIdList\":[],\"handlerType\":1}',NULL,NOW(),NOW()),
(3,3,'付款审核','{\"configIdList\":[],\"handlerType\":1}',NULL,NOW(),NOW()),
(4,4,'收款审核','{\"configIdList\":[],\"handlerType\":1}',NULL,NOW(),NOW());
INSERT INTO `t_flow_task` VALUES 
(24,2,1,'开始节点',1,'{}','','','0','',NOW(),NOW()),
(25,2,1,'审批节点',2,'{\"handlerType\":2,\"configIdList\":[13],\"serviceName\":\"\"}','','','24','',NOW(),NOW()),
(26,2,1,'审批节点',2,'{\"handlerType\":2,\"configIdList\":[14],\"serviceName\":\"\"}','oilCardRechargeCheckTaskListener','','25','',NOW(),NOW()),
(27,2,1,'抄送节点',4,'{\"handlerType\":2,\"configIdList\":[12],\"serviceName\":\"\"}','','','26','',NOW(),NOW()),
(28,3,1,'开始节点',1,'{}','','','0','',NOW(),NOW()),
(29,3,1,'审批节点',2,'{\"handlerType\":2,\"configIdList\":[15],\"serviceName\":\"\"}','','','28','',NOW(),NOW()),
(30,3,1,'审批节点',2,'{\"handlerType\":2,\"configIdList\":[14],\"serviceName\":\"\"}','','','29','',NOW(),NOW()),
(31,3,1,'抄送节点',4,'{\"handlerType\":2,\"configIdList\":[12],\"serviceName\":\"\"}','','','30','',NOW(),NOW());

INSERT INTO `t_serial_number` VALUES
(1,'油卡余额变动记录ID','YK[yyyy][mm][dd]NO[nnnnn]','day',1000,10,'例：2021101501001',1028,NOW(),NOW(),NOW()),
(2,'Etc余额变动记录ID','ETC[yyyy][mm][dd]NO[nnnnn]','day',1000,10,'例：2021101501001',1015,NOW(),NOW(),NOW()),
(3,'加油记录ID','JY[yyyy][mm][dd]NO[nnnnn]','day',1000,10,'例：2021101501001',1018,NOW(),NOW(),NOW()),
(4,'运单号','TYD[yyyy][mm][dd][nnnn]','day',1,10,NULL,38,NOW(),NOW(),NOW()),
(5,'订单号','TDD[yyyy][mm][dd][nnnn]','day',1,10,NULL,16,NOW(),NOW(),NOW()),
(6,'合同编号','HT[yyyy][mm][dd][nnnn]','day',1,10,NULL,11,NOW(),NOW(),NOW()),
(7,'付款单号','TFK[yyyy][mm][dd][nnnn]','day',1,10,NULL,21,NOW(),NOW(),NOW()),
(8,'收款单','SK[yyyy][mm][dd][nnnn]','day',1,10,NULL,12,NOW(),NOW(),NOW()),
(9,'车辆费用','CLFY[yyyy][mm][dd][nnnn]','day',1,10,NULL,4,NOW(),NOW(),NOW()),
(10,'资产','ZC[yyyy][mm][dd][nnnn]','day',1,10,NULL,8,NOW(),NOW(),NOW()),
(11,'资产采购','ZCCG[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,6,NOW(),NOW(),NOW()),
(12,'资产领用','ZCLY[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,5,NOW(),NOW(),NOW()),
(13,'资产退还','ZCTH[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,8,NOW(),NOW(),NOW()),
(14,'资产借用','ZCJY[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,5,NOW(),NOW(),NOW()),
(15,'资产归还','ZCGH[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,5,NOW(),NOW(),NOW()),
(16,'资产调拨','ZCDB[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,8,NOW(),NOW(),NOW()),
(17,'资产转移','ZCZY[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,11,NOW(),NOW(),NOW()),
(18,'资产维修登记','ZCWX[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,2,NOW(),NOW(),NOW()),
(19,'资产维修报废','ZCBF[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,7,NOW(),NOW(),NOW()),
(20,'资产盘点','ZCPD[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,8,NOW(),NOW(),NOW()),
(21,'费用申请','FYSQ[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,2,NOW(),NOW(),NOW()),
(22,'自有车费用登记','FYDJ[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,8,NOW(),NOW(),NOW()),
(23,'资产折旧','ZCZJ[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,5,NOW(),NOW(),NOW()),
(24,'低值易耗品','HC[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,2,NOW(),NOW(),NOW()),
(25,'低值易耗品采购','HCCG[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,11,NOW(),NOW(),NOW()),
(26,'低值易耗品领用','HCLY[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,2,NOW(),NOW(),NOW()),
(27,'低值易耗品盘点','HCPD[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,5,NOW(),NOW(),NOW()),
(28,'挂靠车-费用登记','GKCFYDJ[yyyy][mm][dd][nnnn]','DAY',1,10,NULL,94,NOW(),NOW(),NOW()),
(29,'油卡充值申请','TYKCZ[yyyy][mm][dd][nnnn]','day',1,10,NULL,45,NOW(),NOW(),NOW());

INSERT INTO `t_system_config` VALUES
(1,'万能密码','super_password','789321','789321',NOW(),NOW()),
(2,'本地上传url前缀','local_upload_url_prefix','http://localhost/file/',NULL,NOW(),NOW()),
(3,'证件到期-提醒时间设置','expired_certificate_expire_reminder_time','{\"typeList\":[{\"days\":1,\"type\":1},{\"days\":2,\"type\":2},{\"days\":3,\"type\":3},{\"days\":1,\"type\":4},{\"days\":3,\"type\":5},{\"days\":3,\"type\":6},{\"days\":3,\"type\":7},{\"days\":3,\"type\":8},{\"days\":4,\"type\":9},{\"days\":3,\"type\":10},{\"days\":22,\"type\":11}],\"updateName\":\"豆妹\",\"updateTime\":\"2022-08-19T11:19:54.237\"}','更新人：管理员',NOW(),NOW()),
(4,'销售角色编码','sales_role_code','sales_role',NULL,NOW(),NOW()),
(5,'客服角色编码','customer_service_role_code','customer_role',NULL,NOW(),NOW()),
(6,'调度角色编码','schedule_role_code','schedule_role',NULL,NOW(),NOW()),
(10,'司机端默认用户名','default_driver_name','TMS',NULL,NOW(),NOW()),
(11,'隐私协议','privacy_agreement','隐私协议','',NOW(),NOW()),
(12,'用户协议','user_agreement','用户协议','',NOW(),NOW()),
(13,'客服电话','customer_service_telephone_numbers','0375-7777777','',NOW(),NOW()),
(14,'IOS审核配置','iso_audit_config','{\"auditSwitch\": false,\"version\": \"1.0.0\" }','',NOW(),NOW()),
(15,'安卓审核配置','android_audit_flag','{\"auditSwitch\": false,\"version\": \"1.0.0\" }','',NOW(),NOW()),
(23,'自有车维修费用分类ID','car_cost_maintenance_category_id','14','',NOW(),NOW()),
(24,'自有车其他费用分类ID','car_cost_other_category_id','1','',NOW(),NOW()),
(25,'自有车尿素费用分类ID','car_cost_urea_category_id','12','',NOW(),NOW()),
(26,'APP端是否展示订单','app_show_order','true','',NOW(),NOW()),
(27,'APP端是否显示运单','app_show_waybill','true','',NOW(),NOW()),
(28,'强制修改密码标识','force_edit_pwd_flag','true','强制修改：true\n不强制修改： false',NOW(),NOW()),
(29,'强制修改密码天数','force_edit_pwd_days','7','',NOW(),NOW()),
(30,'财务角色编码','finance_role_code','finance_role',NULL,NOW(),NOW()),
(31,'统计角色编码','summary_role_code','summary_role',NULL,NOW(),NOW()),
(32,'人事角色编码','hr_role_code','hr_role',NULL,NOW(),NOW()),
(35,'禁运物品说明','embargo_statement','<div class=\"detCont\">       <div class=\"detBox clearfix\">         <div class=\"detFl\">           <div style=\"background: #fff;margin-bottom: 20px;\"><h1             style=\"font-size: 30px;font-weight: normal;line-height: 1.46;margin-bottom: 30px;text-align: center\">禁限物品运输说明</h1>             <div class=\"artCont\" style=\"font-size: 16px;line-height: 1.8;word-break: break-all;\"><p>               <p>为了切实提升运输安全管理，保障人民生命财产安全，不支持运输下列货物：</p>               <p>1、现钞，秒票、人民币、钱。</p>               <p>2、各类武器、弹药、手枪、枪支、子弹、炮弹、手榴弹、地雷、炸弹等。</p>               <p>3、各类易爆炸性物品。如雷管、炸药、火药、鞭炮等。</p>               <p>4、各类易燃烧性物品，包括液体、气体和固体。如汽油、煤油、桐油、酒精、生漆、柴油、气雾剂、气体打火机、瓦斯气瓶、磷、硫磺、火柴等。</p>               <p>5、各类易腐蚀性物品，如火硫酸、盐酸、硝酸、有机溶剂、农药、双氧水、危险化学品等。</p>               <p>6、各类放射性元素及容器，如钴、钚，钋、氡、钫、镭、锕、钍、镤、铀等。</p>               <p>7、各类烈性毒药，如铊、砷、三氧化砷、氧化亚砷、白砷、灰砷、金属砷，砒霜，氰化物，钾氰化物，钠氰化物、氢氰化物等。</p>               <p>8、各类麻醉药物，如鸦片(包括罂粟壳、花、苞、叶)吗啡、可卡因、海洛因、大麻、冰毒、麻黄素及其它制品等。</p>               <p>9、各类生化制品和传染性物品，如炭疽、危险性病菌、毒气、毒素、医药用废弃物等。</p>               <p>10、各种危害国家安全和社会政治稳定以及淫秽出版物、宣传片、印刷品</p>               <p>11、各种妨害公共卫生的物品，如尸骨、动物器官、肢体、未经硝制的的兽皮、未经药制的兽骨等</p>               <p>12.国家法律、法规、行政规章命令禁止流通、进出境物品。如国家秘密文件和资料、国家货币及伪造货币和有价证券、仿真武器、濒危野生动物及其仿制品等。</p>               <p>13、其他国家法律法规禁止运输的，在运输、装卸和贮存保管过程中容易造成人身伤亡和财产损毁而需要特别防护的货物。</p>                <p>对于国家法律法规禁止以上限制运输的物品，平台作为网络货运人无法进行运输，托运人不应提交相关订单。因托运人故意隐瞒运输货物的性质而造成损失，托运人需要承担一切经济和法律后果。</p>             </div>           </div>         </div>       </div>     </div>','',NOW(),NOW());

SET FOREIGN_KEY_CHECKS = 1;
