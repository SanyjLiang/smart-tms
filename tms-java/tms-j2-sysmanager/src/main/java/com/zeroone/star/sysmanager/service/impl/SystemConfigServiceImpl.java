package com.zeroone.star.sysmanager.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigAddDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigUpdateDTO;
import com.zeroone.star.project.query.j2.sm.sc.SystemConfigQuery;
import com.zeroone.star.project.vo.j2.sm.sc.SystemConfigVO;
import com.zeroone.star.sysmanager.entity.SystemConfig;
import com.zeroone.star.sysmanager.mapper.SystemConfigMapper;
import com.zeroone.star.sysmanager.service.ISystemConfigService;
import org.springframework.stereotype.Service;

/**
 * 系统参数业务实现
 * <p>ServiceImpl 的两个泛型顺序固定：先 Mapper，后实体；父类里已经有一个 baseMapper 字段，
 * 所以这里不需要再注入一遍 Mapper。</p>
 */
@Service
public class SystemConfigServiceImpl extends ServiceImpl<SystemConfigMapper, SystemConfig>
        implements ISystemConfigService {

    @Override
    public PageDTO<SystemConfigVO> querySystemConfigPage(SystemConfigQuery query) {
        // 1. 分页对象：第几页 + 每页几条；两个值已在 Controller 侧被 @Min(1) 拦过，到这里一定是正数
        Page<SystemConfig> page = new Page<>(query.getPageIndex(), query.getPageSize());

        // 2. 查询条件：两个条件都是可选的，没传值就不拼进 SQL
        //    第一个参数是 boolean 开关，false 时这个 like 整体不参与 SQL，避免拼出 LIKE '%%' 导致全表扫描
        LambdaQueryWrapper<SystemConfig> wrapper = Wrappers.lambdaQuery(SystemConfig.class);
        wrapper.like(hasText(query.getConfigName()),
                SystemConfig::getConfigName, query.getConfigName());
        wrapper.like(hasText(query.getConfigKey()),
                SystemConfig::getConfigKey, query.getConfigKey());

        // 3. 排序：新增的排前面；再按 id 兜一层保证顺序稳定，否则同一批 SQL 翻页可能重复或漏行
        wrapper.orderByDesc(SystemConfig::getCreateTime);
        wrapper.orderByDesc(SystemConfig::getSystemConfigId);

        // 4. 执行：分页插件（MybatisPlusConfig 里的 PaginationInnerInterceptor）自动补 LIMIT 和 COUNT
        Page<SystemConfig> result = baseMapper.selectPage(page, wrapper);

        // 5. 转 VO：PageDTO.create 内部用 BeanUtil 按同名同类型字段搬运，实体和 VO 的 7 个字段刚好对上
        return PageDTO.create(result, SystemConfigVO::new);
    }

    @Override
    public SystemConfigVO querySystemConfigByKey(String configKey) {
        // 第二个参数 false：万一库里有重复键也不抛异常，取第一条（读路径不该因为脏数据 500）
        SystemConfig entity = getOne(
                Wrappers.lambdaQuery(SystemConfig.class)
                        .eq(SystemConfig::getConfigKey, configKey),
                false);

        if (entity == null) {
            return null;  // 先判空再转换，否则 BeanUtil 会 NPE
        }

        SystemConfigVO vo = new SystemConfigVO();
        BeanUtil.copyProperties(entity, vo);
        return vo;
    }

    @Override
    public Long addSystemConfig(SystemConfigAddDTO addDTO) {
        // 表里只有普通索引没有唯一索引，所以「键重复」只能先查一次；
        // 并发下这一步挡不住，真正的兜底要靠数据库唯一索引（这件事需要改表结构，先留 TODO）
        long exists = count(Wrappers.lambdaQuery(SystemConfig.class)
                .eq(SystemConfig::getConfigKey, addDTO.getConfigKey()));
        if (exists > 0) {
            return 0L;  // 键重复：不写库，交给 Controller 换成前端能看懂的提示
        }

        // DTO -> Entity：源在前、目标在后；id 和两个时间字段 DTO 里没有，所以拷完仍是 null，
        // 后面由雪花算法（@TableId ASSIGN_ID）和 MetaObjectHandler（@TableField fill）分别补上
        SystemConfig entity = new SystemConfig();
        BeanUtil.copyProperties(addDTO, entity);

        // save 里做三件事：INSERT 前用雪花算法生成 systemConfigId、填 createTime/updateTime、再执行 INSERT
        return save(entity) ? 1L : 0L;
    }

    @Override
    public Long modifySystemConfig(SystemConfigUpdateDTO updateDTO) {
        // 先确认这条记录还在：否则 updateById 返回 false，分不清是「不存在」还是「没改动」
        if (getById(updateDTO.getSystemConfigId()) == null) {
            return 0L;
        }

        SystemConfig entity = new SystemConfig();
        BeanUtil.copyProperties(updateDTO, entity);
        // entity 里只有 id、configName、configValue、remark 有值，configKey 是 null；
        // updateById 默认跳过 null 字段（NOT_NULL 策略），所以参数键不会被覆盖成 null
        return updateById(entity) ? 1L : 0L;
    }

    @Override
    public Long removeSystemConfig(Long systemConfigId) {
        return removeById(systemConfigId) ? 1L : 0L;
    }

    /**
     * 判断字符串是否真的有内容（null、空串、纯空格都算没有）
     */
    private boolean hasText(String value) {
        return value != null && !value.isBlank();
    }
}
