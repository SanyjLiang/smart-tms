#pragma once
#ifndef _DRIVERBANKCARDLIST_DO_
#define _DRIVERBANKCARDLIST_DO_
#include "../DoInclude.h"

/**
 * 银行信息表DO类
 */
class DriverBankCardListDO : public BaseDO
{
	// 给DO添加成员
	// 银行ID
	MYSQL_SYNTHESIZE(string, bank_id, Bank_id);
	// 司机ID
	MYSQL_SYNTHESIZE(string, driver_id, Driver_id);
	// 银行类型
	MYSQL_SYNTHESIZE(string, bank_type, Bank_type);
	// 银行名称
	MYSQL_SYNTHESIZE(string, bank_name, Bank_name);
	// 支行名称
	MYSQL_SYNTHESIZE(string, bank_branch_name, Bank_branch_name);
	// 开户名
	MYSQL_SYNTHESIZE(string, account_name, Account_name);
	// 银行账号
	MYSQL_SYNTHESIZE(string, bank_account, Bank_account);
	// 附件
	MYSQL_SYNTHESIZE(string, bank_card_front_attachment, Bank_card_front_attachment);
	// 默认状态
	MYSQL_SYNTHESIZE(bool, default_flag, Default_flag);
	// 是否为纳税人信息
	MYSQL_SYNTHESIZE(bool, taxpayer_flag, Taxpayer_flag);
	// 删除状态
	MYSQL_SYNTHESIZE(bool, deleted_flag, Deleted_flag);
	// 创建人ID
	MYSQL_SYNTHESIZE(string, create_user_id, Create_user_id);
	// 创建人
	MYSQL_SYNTHESIZE(string, create_user_name, Create_user_name);
	// 创建人类型
	MYSQL_SYNTHESIZE(bool, create_user_type, Create_user_type);
	// 创建人类型描述
	MYSQL_SYNTHESIZE(string, create_user_type_desc, Create_user_type_desc);
	// 更新时间
	MYSQL_SYNTHESIZE(string, update_time, Update_time);
	// 创建时间
	MYSQL_SYNTHESIZE(string, create_time, Create_time);
	//银行卡户主名
	MYSQL_SYNTHESIZE(string, driver_name, Driver_name);

public:
	DriverBankCardListDO() : BaseDO("t_driver_bank")
	{
		// 给DO添加数据库字段
		// 银行ID（主键）
		MYSQL_ADD_FIELD_PK("bank_id", "s", bank_id);
		// 司机ID
		MYSQL_ADD_FIELD("driver_id", "s", driver_id);
		// 银行类型
		MYSQL_ADD_FIELD("bank_type", "s", bank_type);
		// 银行名称
		MYSQL_ADD_FIELD("bank_name", "s", bank_name);
		// 支行名称
		MYSQL_ADD_FIELD("bank_branch_name", "s", bank_branch_name);
		// 开户名
		MYSQL_ADD_FIELD("account_name", "s", account_name);
		// 银行账号
		MYSQL_ADD_FIELD("bank_account", "s", bank_account);
		// 附件
		MYSQL_ADD_FIELD("bank_card_front_attachment", "s", bank_card_front_attachment);
		// 默认状态
		MYSQL_ADD_FIELD("default_flag", "b", default_flag);
		// 是否为纳税人信息
		MYSQL_ADD_FIELD("taxpayer_flag", "b", taxpayer_flag);
		// 删除状态
		MYSQL_ADD_FIELD("deleted_flag", "b", deleted_flag);
		// 创建人ID
		MYSQL_ADD_FIELD("create_user_id", "s", create_user_id);
		// 创建人
		MYSQL_ADD_FIELD("create_user_name", "s", create_user_name);
		// 创建人类型
		MYSQL_ADD_FIELD("create_user_type", "b", create_user_type);
		// 创建人类型描述
		MYSQL_ADD_FIELD("create_user_type_desc", "s", create_user_type_desc);
		// 更新时间
		MYSQL_ADD_FIELD("update_time", "s", update_time);
		// 创建时间
		MYSQL_ADD_FIELD("create_time", "s", create_time);
	}
};

// 给DriverBankCardListDO智能指针设定一个别名方便使用
typedef std::shared_ptr<DriverBankCardListDO> PtrDriverBankCardListDO;
#endif // !_BANK_DO_