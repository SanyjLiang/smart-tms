package com.zeroone.star.project.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.project.entity.ContractTemplateDO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

/**
 * <p>
 * 合同模板 Mapper 接口
 * </p>
 *
 * @author 奈奈
 * @since 2026-11-21
 */
@Mapper
public interface ContractTemplateMapper extends BaseMapper<ContractTemplateDO> {

    /**
     * 统计引用了指定模板的未删除合同类型数量
     */
    @Select("""
            <script>
            SELECT COUNT(1)
            FROM t_contract_type
            WHERE deleted_flag = 0
              AND template_id IN
            <foreach collection="ids" item="id" open="(" separator="," close=")">#{id}</foreach>
            </script>
            """)
    long countContractTypeRefs(@Param("ids") List<Long> ids);

    /**
     * 统计引用了指定模板的未删除合同数量
     */
    @Select("""
            <script>
            SELECT COUNT(1)
            FROM t_contract
            WHERE deleted_flag = 0
              AND template_id IN
            <foreach collection="ids" item="id" open="(" separator="," close=")">#{id}</foreach>
            </script>
            """)
    long countContractRefs(@Param("ids") List<Long> ids);
}
