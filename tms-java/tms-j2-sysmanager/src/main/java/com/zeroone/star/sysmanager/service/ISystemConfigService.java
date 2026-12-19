package com.zeroone.star.sysmanager.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigAddDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigUpdateDTO;
import com.zeroone.star.project.query.j2.sm.sc.SystemConfigQuery;
import com.zeroone.star.project.vo.j2.sm.sc.SystemConfigVO;
import com.zeroone.star.sysmanager.entity.SystemConfig;

/**
 * 系统参数业务接口
 * <p>继承 IService 白拿单表增删改查（save / updateById / removeById / getById / page ...），
 * 这里只声明 5 个和业务相关的方法。</p>
 */
public interface ISystemConfigService extends IService<SystemConfig> {

    /**
     * 条件 + 分页查询，返回给前端的是 VO
     *
     * @param query 参数名称、参数键（都可不传）+ 分页参数
     * @return 分页结果，rows 里是完整数据
     */
    PageDTO<SystemConfigVO> querySystemConfigPage(SystemConfigQuery query);

    /**
     * 按参数键取一条
     *
     * @param configKey 参数键
     * @return 找到了返回 VO，没找到返回 null（不抛异常，调用方自己判空）
     */
    SystemConfigVO querySystemConfigByKey(String configKey);

    /**
     * 新增
     *
     * @param addDTO 参数名称、参数键、参数值、备注
     * @return 1 表示成功；0 表示参数键已存在（业务可预期失败，用返回值表达，不抛异常）
     */
    Long addSystemConfig(SystemConfigAddDTO addDTO);

    /**
     * 修改（参数键不可改，所以入参里没有 configKey）
     *
     * @param updateDTO 主键 + 名称、值、备注
     * @return 1 表示成功；0 表示这条数据不存在
     */
    Long modifySystemConfig(SystemConfigUpdateDTO updateDTO);

    /**
     * 删除
     *
     * @param systemConfigId 主键
     * @return 1 表示成功；0 表示这条数据不存在
     */
    Long removeSystemConfig(Long systemConfigId);
}
