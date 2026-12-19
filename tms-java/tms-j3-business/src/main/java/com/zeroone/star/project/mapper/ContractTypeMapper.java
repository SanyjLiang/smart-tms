package com.zeroone.star.project.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.zeroone.star.project.entity.ContractTypeDO;
import com.zeroone.star.project.query.j3.contracttype.ContractTypeQuery;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * 业务资料-合同类型 Mapper
 *
 * @author j3
 * @since 2026-11-24
 */
@Mapper
public interface ContractTypeMapper
        extends BaseMapper<ContractTypeDO> {

    /**
     * 查询合同类型名称列表
     */
    List<ContractTypeDO> selectContractTypeNames();

    /**
     * 条件分页查询合同类型列表
     *
     * @param page 分页对象
     * @param query 查询条件
     * @return 分页查询结果
     */
    IPage<ContractTypeDO> selectContractTypePage(IPage<ContractTypeDO> page, @Param("query") ContractTypeQuery query);

    /**
     * 统计同名且未删除的合同类型数量
     */
    long countByName(@Param("name") String name, @Param("excludeId") Long excludeId);
}
