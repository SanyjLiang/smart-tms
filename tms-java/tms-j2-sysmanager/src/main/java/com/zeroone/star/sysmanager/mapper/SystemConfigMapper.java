package com.zeroone.star.sysmanager.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.sysmanager.entity.SystemConfig;

/**
 * 系统参数数据访问接口
 * <p>BaseMapper 已经按实体绑定好了表，单表增删改查（含分页、条件构造器）全部现成，
 * 所以这里不需要写任何 SQL；将来要写多表 SQL 时，把方法声明在这里，SQL 放 resources/mapper 下的同名 XML。</p>
 */
public interface SystemConfigMapper extends BaseMapper<SystemConfig> {
}
