# 司机端费用模块业务流程与需求分析规范文档

> **所属项目**：零壹 TMS（zero-one-tms）  
> **小组编号**：C++ 4 组（c4）  
> **责任接口**：**申请出车款**、**编辑出车款**、**编辑尿素费用**  
> **对应工单**：阿里云效 `ID AOXA-14: 03 分析项目需求与业务流程`  
> **版本计划参考**：`documents/01、项目计划/版本计划.emmx`（含底层便签备注解密）  
> **配套交付件**：`司机费用数据库设计分析与优化建议.xlsx`  

---

## 零、 需求分析文字描述（对照版本计划与原型标准）

严格对照任务示例中关于“字段包含关系、表单填充、功能用途、前置约束”的规范格式，对 3 个功能点编写标准需求分析文字描述：

---

### 功能点一：【申请出车款】需求分析描述

- **【功能用途与场景】**：
  - 用于司机在出车前或长途运输途中预借备用金（现金支出）。解决司机行车过程中的应急垫资需求（如过桥过路、临时维修、食宿等）。
- **【字段包含关系与表单数据】**：
  - **字段包含**：关联运单ID（`waybill_id`，支持为空）、车辆ID（`vehicle_id`）、司机ID（`driver_id`）、申请金额（`amount`，必填）、凭证附件图片（`attachment`，可多张）、申请事由说明（`remark`）。
  - **字段联动与填充**：若选择关联运单，系统自动带出当前运单关联的车辆车牌号、司机姓名；若选择无运单直接申请，则自动带出当前登录司机及其主驾车辆信息。
- **【交互原型与操作路径】**：
  - 入口：移动端首页【上报】卡片 $\rightarrow$ 下方【费用申请】 $\rightarrow$ 点击【出车款】（或运单列表运输中运单 $\rightarrow$ 【在途费用】 $\rightarrow$ 【申请出车款】）。
  - 交互流程：进入“选择运单”列表（展示运输中运单、装卸货地点），底部提供【暂无运单，直接上报】；点击进入表单填写金额与说明，上传附件提交。
- **【前置约束与业务规则（版本计划官方备注）】**：
  - **关联规则**：*“上报费用，可以关联运单，也可不关联运单”*。
  - **运单约束**：若关联运单，运单状态必须为“运输中（状态 20）”，且财务尚未在主流程执行“确认费用”（已确认锁费的运单禁止追加借款）。
  - **审批协同规则**：*“如果费用需要工作流审批，此时会产生工作流数据和通知消息”*，提交后自动流转至车队长/财务审批岗。
- **【关联数据库与状态流转】**：
  - 核心持久化表：`t_car_cost_cash_receive`（自有车-现金收入/出车款表）。
  - 初始写入状态：`audit_status = 10 (待审核)`；审批通过为 `20 (待打款)`；出纳实际放款后更新为 `30 (已打款)`；驳回为 `40 (已驳回)` 并记录 `audit_remark`。

---

### 功能点二：【编辑出车款】需求分析描述

- **【功能用途与场景】**：
  - 用于出车款申请在未审核前发现数据有误，或被车队长/财务审核驳回后，司机修改金额、事由、凭据附件并重新提交复审。
- **【字段包含关系与表单数据】**：
  - **字段包含**：原出车款主键（`cash_receive_id`，必传）、修改后的金额（`amount`）、重新选择的关联运单（`waybill_id`）、新上传的凭据图片（`attachment`）、重新填写的申请原因（`remark`）。
  - **表单数据回填**：进入页面自动回显原申请记录的金额、车牌号、运单号及历史附件；若为驳回记录，在表单顶部显著高亮回显原 `audit_remark`（驳回原因）。
- **【交互原型与操作路径】**：
  - 入口：移动端首页【上报】或运单【在途费用】 $\rightarrow$ 【出车款申请记录】列表 $\rightarrow$ 对应记录点击【编辑】。
  - 交互流程：唤起编辑表单，自动回填原数据，修改后点击【重新提交】。
- **【前置约束与业务规则（版本计划官方备注）】**：
  - **官方便签核心规则**：*“待审核的出车款申请可以编辑”*。
  - **状态机准入守卫**：
    - **仅允许当前状态为 `10(待审核)` 或 `40(已驳回)` 时进行编辑**！
    - 若款项已被审核通过（状态 20）或已被财务放款打款（状态 30），后端强制抛出异常阻断修改（“该借款已审核或已打款，严禁修改”）。
  - **状态机重置机制**：
    - 重新提交后，无论原状态是待审还是驳回，**强制重置为 `audit_status = 10 (重新进入待审核)`**；
    - **清空历史驳回记录**：`audit_remark = NULL`；
    - 刷新更新时间：`update_time = NOW()`。
- **【关联数据库】**：
  - 核心持久化表：`t_car_cost_cash_receive`。

---

### 功能点三：【编辑尿素费用】需求分析描述

- **【功能用途与场景】**：
  - 用于柴油重卡司机在沿途加注车用尿素后修改已上报的尿素消费记录。适用于金额填错、支付方式（现金/油卡）选错、发票凭据补传，或被财务驳回后的修改重报。
- **【字段包含关系与表单数据】**：
  - **字段包含**：原尿素记录ID（`urea_pay_id`，必传）、关联运单（`waybill_id`）、支付方式（`pay_mode`：1-现金，2-油卡）、油卡ID（`oil_card_id`，油卡支付时必选）、总金额（`amount`）、加注升数（`volume`，优化字段）、单价（`unit_price`，优化字段）、小票发票凭证（`attachment`）、备注说明（`remark`）。
  - **表单数据回填**：表单自动回填原尿素记录的金额、支付类型、原油卡号及凭据图片。
- **【交互原型与操作路径】**：
  - 入口：移动端首页【上报】 $\rightarrow$ 四宫格点击【尿素】 $\rightarrow$ 尿素记录列表 $\rightarrow$ 对应记录点击【编辑】。
  - 交互流程：表单回显，修改金额/支付方式，重新上传加注机小票拍照，点击【确认修改】。
- **【前置约束与业务规则（版本计划官方备注）】**：
  - **官方便签核心规则**：*“待审核的尿素费用可以编辑”*。
  - **主流程全局锁费红线**：所属运单必须未被财务执行“确认费用”。主流程中一旦财务确认费用，该运单在途所有费用（尿素、现金、加油、ETC）**强制整单锁定，绝对禁止新增与编辑**！
  - **支付方式差异分支**：
    - 若选择现金支付（`pay_mode = 1`）：校验金额与报销凭据；
    - 若选择油卡/专卡（`pay_mode = 2`）：校验油卡卡片状态（是否挂失/过期）及卡内可用余额，联动计算油卡扣款差额。
  - **状态机重置**：修改成功后将 `audit_status` 重置为 `10 (待审核)`，重新推送待审，并联动重算运单预估总成本。
- **【关联数据库】**：
  - 核心持久化表：`t_car_cost_urea_pay`（自有车-尿素支出表）。
  - 联动表：`t_waybill`（运单主表与锁费校验）、`t_oil_card`（油卡账户校验）。

---

## 一、 业务流程图（纯菱形·扁平紧凑版·左右长上下短）

> **绘图标准**：
> - 菱形全部使用扁平菱形（ProcessOn 参数：`宽 120px × 高 34px`，长宽比约 3.5:1）；
> - 单一垂直主干自顶向下贯穿，异常一律向右水平引出并就近终止，零连线交叉。

### 1. 【申请出车款】业务流程图
```mermaid
%%{init: {'flowchart': {'nodeSpacing': 15, 'rankSpacing': 20, 'curve': 'linear'}}}%%
flowchart TD
    classDef startEnd fill:#2B6CB0,stroke:#1A365D,stroke-width:2px,color:#fff;
    classDef process fill:#EDF2F7,stroke:#4A5568,stroke-width:1px,color:#1A202C;
    classDef decision fill:#FEFCBF,stroke:#B7791F,stroke-width:1px,color:#744210;
    classDef error fill:#FED7D7,stroke:#C53030,stroke-width:1px,color:#9B2C2C;
    classDef success fill:#C6F6D5,stroke:#2F855A,stroke-width:1px,color:#22543D;
    classDef db fill:#EBF8FF,stroke:#3182CE,stroke-width:1px,stroke-dasharray: 3 3,color:#2B6CB0;

    Start(["开始：发起出车款申请"]):::startEnd --> S1["录入申请：金额、原因、凭据附件、关联运单"]:::process
    
    S1 --> D1{"司机状态正常？"}:::decision
    D1 -- 异常/禁用 --> E1(["终止：账号状态非法"]):::error
    D1 -- 正常 --> D2{"无超额在途借款？"}:::decision
    
    D2 -- 存在超额 --> E2(["终止：在途借款超标"]):::error
    D2 -- 额度合规 --> D3{"是否关联运单？"}:::decision
    
    D3 -- 是 --> D4{"运单运输中且未锁费？"}:::decision
    D4 -- 否(不可借) --> E3(["终止：运单费用已锁定"]):::error
    D4 -- 是(可用) --> S2
    D3 -- 否(直接申请) --> S2["进入限额校验"]:::process
    
    S2 --> D5{"申请金额合规？"}:::decision
    D5 -- 超标/非法 --> E4(["终止：金额超出限额"]):::error
    D5 -- 校验通过 --> S3["生成记录：audit_status = 10(待审核)"]:::process
    
    S3 --> DB1[("落库：t_car_cost_cash_receive")]:::db
    DB1 --> S4["推送待办消息至审批岗"]:::process
    
    S4 --> D6{"管理端审核结果？"}:::decision
    
    %% 对称平行分支
    D6 -- 审核驳回 --> R1["更新 audit_status = 40(已驳回)<br/>回填 audit_remark 驳回原因"]:::process
    R1 --> R2["通知司机端：申请被驳回"]:::process
    R2 --> EndReject(["结束：等待修改"]):::startEnd
    
    D6 -- 审核通过 --> P1["更新 audit_status = 20(待打款)"]:::process
    P1 --> P2["出纳放款打款：audit_status = 30(已打款)"]:::process
    P2 --> P3["联动更新运单成本与资金流水"]:::process
    P3 --> EndSuccess(["结束：出车款打款完成"]):::success
```

---

### 2. 【编辑出车款】业务流程图
```mermaid
%%{init: {'flowchart': {'nodeSpacing': 15, 'rankSpacing': 20, 'curve': 'linear'}}}%%
flowchart TD
    classDef startEnd fill:#2B6CB0,stroke:#1A365D,stroke-width:2px,color:#fff;
    classDef process fill:#EDF2F7,stroke:#4A5568,stroke-width:1px,color:#1A202C;
    classDef decision fill:#FEFCBF,stroke:#B7791F,stroke-width:1px,color:#744210;
    classDef error fill:#FED7D7,stroke:#C53030,stroke-width:1px,color:#9B2C2C;
    classDef success fill:#C6F6D5,stroke:#2F855A,stroke-width:1px,color:#22543D;
    classDef db fill:#EBF8FF,stroke:#3182CE,stroke-width:1px,stroke-dasharray: 3 3,color:#2B6CB0;

    Start(["开始：发起编辑出车款"]):::startEnd --> S1[("查询原记录：t_car_cost_cash_receive")]:::db
    
    S1 --> D1{"记录存在且属本人？"}:::decision
    D1 -- 否 --> E1(["终止：无权操作该申请"]):::error
    D1 -- 是 --> D2{"原状态为待审(10)或驳回(40)？"}:::decision
    
    D2 -- "已通过(20)或已打款(30)" --> E2(["终止红线：已放款，严禁修改"]):::error
    D2 -- 允许编辑 --> S2["录入修改参数：金额、运单、凭证、备注"]:::process
    
    S2 --> D3{"修改后金额合法？"}:::decision
    D3 -- 金额超标 --> E3(["终止：金额超出限额"]):::error
    D3 -- 金额合规 --> D4{"是否修改了运单？"}:::decision
    
    D4 -- 是 --> D5{"新运单运输中且未锁费？"}:::decision
    D5 -- 运单不可用 --> E4(["终止：新选运单状态非法"]):::error
    D5 -- 运单合规 --> S3
    D4 -- 否 --> S3["组装待更新数据实体"]:::process
    
    S3 --> S4["重置状态机：audit_status = 10(重新待审)<br/>清空历史驳回意见：audit_remark = NULL<br/>更新更新时间：update_time = NOW()"]:::process
    S4 --> DB2[("落库更新：t_car_cost_cash_receive")]:::db
    DB2 --> S5["重新推送待办消息至审批岗"]:::process
    S5 --> EndSuccess(["结束：修改成功，重新排审"]):::success
```

---

### 3. 【编辑尿素费用】业务流程图
```mermaid
%%{init: {'flowchart': {'nodeSpacing': 15, 'rankSpacing': 20, 'curve': 'linear'}}}%%
flowchart TD
    classDef startEnd fill:#2B6CB0,stroke:#1A365D,stroke-width:2px,color:#fff;
    classDef process fill:#EDF2F7,stroke:#4A5568,stroke-width:1px,color:#1A202C;
    classDef decision fill:#FEFCBF,stroke:#B7791F,stroke-width:1px,color:#744210;
    classDef error fill:#FED7D7,stroke:#C53030,stroke-width:1px,color:#9B2C2C;
    classDef success fill:#C6F6D5,stroke:#2F855A,stroke-width:1px,color:#22543D;
    classDef db fill:#EBF8FF,stroke:#3182CE,stroke-width:1px,stroke-dasharray: 3 3,color:#2B6CB0;

    Start(["开始：发起编辑尿素费用"]):::startEnd --> S1[("读取原记录：t_car_cost_urea_pay")]:::db
    
    S1 --> D1{"记录存在且属本人？"}:::decision
    D1 -- 否 --> E1(["终止：无权操作该费用"]):::error
    D1 -- 是 --> D2{"原状态为待审(10)或驳回(40)？"}:::decision
    
    D2 -- 原状态已通过(20) --> E2(["终止：费用已入账，严禁修改"]):::error
    D2 -- 允许编辑 --> D3{"运单未锁费(财务未确认)？"}:::decision
    
    D3 -- 财务已确认费用 --> E3(["终止红线：运单已整体锁费"]):::error
    D3 -- 运单未锁费 --> S2["录入修改参数：金额、升数、单价、凭据"]:::process
    
    S2 --> D4{"支付方式 pay_mode？"}:::decision
    
    %% 平行分支向下
    D4 -- 现金支付 --> P_Cash["校验现金金额与发票凭据"]:::process
    P_Cash --> S3
    
    D4 -- 油卡支付 --> D_Card{"油卡正常且余额充足？"}:::decision
    D_Card -- 异常/不足 --> E4(["终止：油卡状态异常或额度不足"]):::error
    D_Card -- 额度正常 --> P_Card["联动计算油卡预扣差额"]:::process
    P_Card --> S3["组装数据：重置 audit_status = 10(待审核)"]:::process
    
    S3 --> DB2[("更新落库：t_car_cost_urea_pay")]:::db
    DB2 --> S4["重新计算运单在途费用预估汇总"]:::process
    S4 --> S5["推送复审工单至费用审核岗"]:::process
    S5 --> EndSuccess(["结束：尿素修改完成，进入复审"]):::success
```

---

## 二、 数据库表设计分析与优化清单（Excel 文件已生成）

已在当前目录下生成配套分析文件：
📂 `documents/02、项目需求/业务流程文档/细化业务流程/司机费用模块/司机费用数据库设计分析与优化建议.xlsx`

| 涉及表 | 建议新增/调整字段 | 类型 | 业务现状痛点分析 | 优化设计解决方案 |
| :--- | :--- | :--- | :--- | :--- |
| `t_car_cost_cash_receive` | `bank_card_number` | varchar(30) | 司机有多张银行卡，申请出车款时若未明确收款卡，财务容易转错或线下二次核实。 | 申请出车款时默认带出认证卡号，支持选择指定收款账户。 |
| `t_car_cost_cash_receive` | `pay_time` | datetime | 现有表仅有 `create_time`，没有出纳实际放款时间，导致资金流水对账困难。 | 出纳在财务端确认付款后，由系统写入当前打款时间。 |
| `t_car_cost_cash_receive` | `pay_voucher` | varchar(500) | 缺少出纳转账的银行电子回单图片或网银交易流水号，存在审计合规漏洞。 | 允许出纳打款时上传凭单附件或回填流水号。 |
| `t_car_cost_urea_pay` | `volume` | decimal(10,2) | 现有表仅记录总金额 `amount`，没有加注升数。无法计算重卡**百公里尿素能耗比**（防刷后处理作弊）。 | 增加加注容量（升/L）字段，作为必填项并纳入车队能耗看板。 |
| `t_car_cost_urea_pay` | `unit_price` | decimal(10,2) | 缺少单价字段，无法校验 `金额 = 单价 * 升数`，容易录入错误或虚报。 | 增加单价字段，前端自动联动计算并支持微调。 |
| `t_car_cost_urea_pay` | `gas_station_name` | varchar(150) | 缺少加注服务区/加油站地点，不利于真实性核验与油站对账。 | 新增加注站点名称，支持定位带出或手工选择。 |

---

## 三、 阿里云效工单 `ID AOXA-14` 评论区打卡模板

```text
【工单 AOXA-14 需求与业务流程分析汇报】
一、负责功能与接口定位：
本人负责 C++ 4 组以下 3 个核心接口的业务流程梳理与需求分析：
1. 申请出车款（移动端备用金申请，关联 t_car_cost_cash_receive）
2. 编辑出车款（待审/驳回出车款重新修改提交，状态机 40->10 重置）
3. 编辑尿素费用（在途尿素消费修改，关联 t_car_cost_urea_pay，受运单锁费红线约束）

二、需求分析与业务流程梳理成果：
1. 严格对照版本计划及其便签备注，梳理完成了 3 个接口的标准需求分析文字描述（包括功能用途、字段包含关系、原型交互路径、前置约束与状态机）。
2. 按照“单一垂直主干、异常就近水平引出终止、扁平菱形（左右长上下短）、零线条交叉”完成 3 个业务数据流程图绘制。

三、数据库设计优化分析：
全面比对数据库现有设计，针对目前数据设计无法满足“百公里尿素能耗监控”与“出纳打款电子回单存证”的问题，已提出 6 项字段优化方案，并整理归档至 Excel。

四、交付产物路径：
- 细化业务流程文档：documents/02、项目需求/业务流程文档/细化业务流程/司机费用模块/README.md
- 数据库分析与优化建议：documents/02、项目需求/业务流程文档/细化业务流程/司机费用模块/司机费用数据库设计分析与优化建议.xlsx
当前任务进度 100%，请组长与学长审阅！
```
