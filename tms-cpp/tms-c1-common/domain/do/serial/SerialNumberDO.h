#ifndef _SERIAL_NUMBER_DO_
#define _SERIAL_NUMBER_DO_
#include "../DoInclude.h"

/**
 * 单号生成规则 数据对象（t_serial_number）
 */
class SerialNumberDO : public BaseDO
{
    // 主键ID（int）
    MYSQL_SYNTHESIZE(int64_t, serialNumberId, SerialNumberId);
    // 业务名称
    MYSQL_SYNTHESIZE(string, businessName, BusinessName);
    // 格式：[yyyy]年 [mm]月 [dd]日 [nnn]三位数字（可空）
    MYSQL_SYNTHESIZE(string, format, Format);
    // 规则格式：none 无周期 / year 年周期 / month 月周期 / day 日周期
    MYSQL_SYNTHESIZE(string, ruleType, RuleType);
    // 初始值（int unsigned）
    MYSQL_SYNTHESIZE(uint32_t, initNumber, InitNumber);
    // 步长随机数（int unsigned）
    MYSQL_SYNTHESIZE(uint32_t, stepRandomRange, StepRandomRange);
    // 备注（可空）
    MYSQL_SYNTHESIZE(string, remark, Remark);
    // 上次产生的单号（可空）
    MYSQL_SYNTHESIZE(int64_t, lastNumber, LastNumber);
    // 上次产生的单号时间（可空）
    MYSQL_SYNTHESIZE(string, lastTime, LastTime);
    // 更新时间（可空）
    MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
    // 创建时间（可空）
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);

public:
    SerialNumberDO() : BaseDO("t_serial_number")
    {
        MYSQL_ADD_FIELD_PK("serial_number_id", "ll", serialNumberId);
        MYSQL_ADD_FIELD_NULLABLE("business_name", "s", businessName, false);
        MYSQL_ADD_FIELD_NULLABLE("format", "s", format, true);
        MYSQL_ADD_FIELD_NULLABLE("rule_type", "s", ruleType, false);
        MYSQL_ADD_FIELD_NULLABLE("init_number", "ui", initNumber, false);
        MYSQL_ADD_FIELD_NULLABLE("step_random_range", "ui", stepRandomRange, false);
        MYSQL_ADD_FIELD_NULLABLE("remark", "s", remark, true);
        MYSQL_ADD_FIELD_NULLABLE("last_number", "ll", lastNumber, true);
        MYSQL_ADD_FIELD_NULLABLE("last_time", "dt", lastTime, true);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, true);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, true);
    }
};

typedef std::shared_ptr<SerialNumberDO> PtrSerialNumberDO;
#endif