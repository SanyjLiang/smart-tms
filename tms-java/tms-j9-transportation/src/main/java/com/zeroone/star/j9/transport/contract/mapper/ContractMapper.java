package com.zeroone.star.j9.transport.contract.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j9.transport.contract.entity.ContractDO;
import com.zeroone.star.project.query.j9.contract.ContractQuery;
import com.zeroone.star.project.vo.j9.contract.ContractVO.ContractFileVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.time.LocalDateTime;
import java.util.List;

/**
 * 合同 Mapper：MP 通用 CRUD（合同管理2/5）+ 合同分页与附件批量查询（合同管理1）。
 */
@Mapper
public interface ContractMapper extends BaseMapper<ContractDO> {

    @Select("""
        <script>
        SELECT c.contract_id, c.contract_code, c.contract_name, c.signer_type,
               c.sign_type, c.contract_type, ct.name AS contract_type_name,
               responsible.actual_name AS responsible_user_name,
               c.order_no, c.waybill_number, c.contract_file, c.expiration_date,
               c.status, creator.actual_name AS create_user_name, c.create_time, c.remark
        FROM t_contract c
        LEFT JOIN t_contract_type ct ON ct.contract_type_id = c.contract_type
                                    AND ct.deleted_flag = 0
        LEFT JOIN t_employee responsible ON responsible.employee_id = c.responsible_user_id
                                        AND responsible.enterprise_id = c.enterprise_id
        LEFT JOIN t_employee creator ON creator.employee_id = c.create_user_id
                                    AND creator.enterprise_id = c.enterprise_id
        WHERE c.deleted_flag = 0 AND c.enterprise_id = #{enterpriseId}
        <if test="query.keywords != null and query.keywords.trim() != ''">
          AND (c.contract_code LIKE CONCAT('%', #{query.keywords}, '%')
               OR c.contract_name LIKE CONCAT('%', #{query.keywords}, '%')
               OR c.order_no LIKE CONCAT('%', #{query.keywords}, '%'))
        </if>
        <if test="query.status != null">AND c.status = #{query.status}</if>
        <if test="query.contractType != null">AND c.contract_type = #{query.contractType}</if>
        <if test="startTime != null">AND c.create_time &gt;= #{startTime}</if>
        <if test="endTime != null">AND c.create_time &lt; #{endTime}</if>
        ORDER BY c.create_time DESC, c.contract_id DESC
        </script>
        """)
    Page<ContractListRow> selectContractPage(Page<ContractListRow> page,
            @Param("query") ContractQuery query, @Param("enterpriseId") Long enterpriseId,
            @Param("startTime") LocalDateTime startTime, @Param("endTime") LocalDateTime endTime);

    /** Resolve all attachments on the page in one query, avoiding a query per contract. */
    @Select("""
        <script>
        SELECT file_id, folder_type, file_name, file_size, file_type, file_key,
               creator_id, creator_name
        FROM t_file
        WHERE
        <choose>
          <when test="ids != null and !ids.isEmpty()">
            file_id IN
            <foreach collection="ids" item="id" open="(" separator="," close=")">#{id}</foreach>
            <if test="keys != null and !keys.isEmpty()">
              OR file_key IN
              <foreach collection="keys" item="key" open="(" separator="," close=")">#{key}</foreach>
            </if>
          </when>
          <when test="keys != null and !keys.isEmpty()">
            file_key IN
            <foreach collection="keys" item="key" open="(" separator="," close=")">#{key}</foreach>
          </when>
          <otherwise>1 = 0</otherwise>
        </choose>
        </script>
        """)
    List<ContractFileVO> selectFiles(@Param("ids") List<Long> ids, @Param("keys") List<String> keys);
}
