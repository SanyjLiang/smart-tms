// 输入：业绩目标查询条件、目标ID、当前登录员工与企业。
// 输出：业绩目标分页数据、详情与增删改结果。
// 位置：员工业绩目标服务，负责多租户隔离与展示字段拼装。变更时同步更新本说明及所在目录的 README。
package com.zeroone.star.bizoffice.service.performance;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.bizoffice.dao.flow.ApprovalDao.EmployeeIdentity;
import com.zeroone.star.bizoffice.entity.performance.EmployeeSalesTargetDO;
import com.zeroone.star.bizoffice.mapper.performance.EmployeeSalesTargetMapper;
import com.zeroone.star.bizoffice.service.flow.ApprovalActorResolver;
import com.zeroone.star.bizoffice.service.performance.impl.MsEmployeeSalesTargetMapper;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetModifyDTO;
import com.zeroone.star.project.query.j4.bizoffice.performance.EmployeeSalesTargetQuery;
import com.zeroone.star.project.vo.j4.bizoffice.performance.EmployeeSalesTargetVO;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.time.LocalDateTime;
import java.util.Objects;

/**
 * <p>
 * 描述：员工业绩目标服务（列表、详情、增删改）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * <p>说明：企业ID从登录上下文（ApprovalActorResolver）获取，不接受前端传入，保证多租户隔离。</p>
 * @author xiaojun
 * @version 1.0.0
 */
@Slf4j
@Service
@RequiredArgsConstructor
public class EmployeeSalesTargetService {

    /**
     * 默认更新人
     */
    private static final String DEFAULT_UPDATE_NAME = "管理员";

    private final EmployeeSalesTargetMapper mapper;
    private final ApprovalActorResolver actors;
    private final MsEmployeeSalesTargetMapper msMapper;

    /**
     * 分页查询业绩目标列表
     *
     * @param query 查询条件（关键字、年份、月份、分页）
     * @return 分页后的业绩目标列表
     */
    public PageDTO<EmployeeSalesTargetVO> pageList(EmployeeSalesTargetQuery query) {
        EmployeeIdentity actor = actors.currentActor();
        Page<EmployeeSalesTargetVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        mapper.selectTargetPage(page, query, actor.enterpriseId());
        return PageDTO.create(page);
    }

    /**
     * 按业绩目标ID查询详情
     *
     * @param targetId 业绩目标ID
     * @return 业绩目标详情
     */
    public EmployeeSalesTargetVO getDetail(Long targetId) {
        EmployeeIdentity actor = actors.currentActor();
        EmployeeSalesTargetVO detail = mapper.selectTargetDetail(targetId, actor.enterpriseId());
        if (detail == null) {
            throw new ResponseStatusException(HttpStatus.NOT_FOUND, "业绩目标不存在");
        }
        return detail;
    }

    /**
     * 新建业绩目标
     *
     * @param dto 业绩目标新增数据
     * @return 新增业绩目标的主键ID
     */
    @Transactional(rollbackFor = Exception.class)
    public Long add(EmployeeSalesTargetAddDTO dto) {
        EmployeeIdentity actor = actors.currentActor();
        // 校验同一企业下员工年月是否重复（唯一键 enterprise_id + employee_id + year + month）
        checkDuplicate(actor.enterpriseId(), dto.getEmployeeId(), dto.getYear(), dto.getMonth(), null);
        EmployeeSalesTargetDO entity = msMapper.addDtoToDo(dto);
        entity.setEnterpriseId(actor.enterpriseId());
        entity.setUpdateName(DEFAULT_UPDATE_NAME);
        if (mapper.insert(entity) <= 0) {
            log.error("新增业绩目标失败：employeeId={}, year={}, month={}",
                    dto.getEmployeeId(), dto.getYear(), dto.getMonth());
            throw new IllegalStateException("业绩目标新增失败");
        }
        return entity.getTargetId();
    }

    /**
     * 修改业绩目标
     *
     * @param dto 业绩目标修改数据
     * @return 修改的业绩目标主键ID
     */
    @Transactional(rollbackFor = Exception.class)
    public Long modify(EmployeeSalesTargetModifyDTO dto) {
        EmployeeIdentity actor = actors.currentActor();
        EmployeeSalesTargetDO exist = mapper.selectById(dto.getTargetId());
        if (exist == null || !Objects.equals(exist.getEnterpriseId(), actor.enterpriseId())) {
            throw new IllegalArgumentException("业绩目标不存在或已被删除");
        }
        // 校验同一企业下员工年月是否与除自身外的记录重复
        checkDuplicate(actor.enterpriseId(), dto.getEmployeeId(), dto.getYear(), dto.getMonth(), dto.getTargetId());
        EmployeeSalesTargetDO entity = msMapper.modifyDtoToDo(dto);
        entity.setEnterpriseId(actor.enterpriseId());
        entity.setUpdateName(DEFAULT_UPDATE_NAME);
        // 保留原创建时间，仅刷新更新时间
        entity.setCreateTime(exist.getCreateTime());
        entity.setUpdateTime(LocalDateTime.now());
        if (mapper.updateById(entity) <= 0) {
            log.error("修改业绩目标失败：targetId={}", dto.getTargetId());
            throw new IllegalStateException("业绩目标更新失败");
        }
        return entity.getTargetId();
    }

    /**
     * 删除业绩目标
     *
     * @param targetId 待删除的业绩目标ID
     * @return 删除的业绩目标主键ID
     */
    @Transactional(rollbackFor = Exception.class)
    public Long remove(Long targetId) {
        EmployeeIdentity actor = actors.currentActor();
        EmployeeSalesTargetDO exist = mapper.selectById(targetId);
        if (exist == null || !Objects.equals(exist.getEnterpriseId(), actor.enterpriseId())) {
            throw new IllegalArgumentException("业绩目标不存在或已被删除");
        }
        if (mapper.deleteById(targetId) <= 0) {
            log.error("删除业绩目标失败：targetId={}", targetId);
            throw new IllegalStateException("业绩目标删除失败");
        }
        return targetId;
    }

    /**
     * 校验同一企业下员工同年月是否已存在业绩目标
     *
     * @param enterpriseId    企业ID
     * @param employeeId      员工ID
     * @param year            年份
     * @param month           月份
     * @param excludeTargetId 需要排除的业绩目标ID（修改场景传自身ID，新增场景传null）
     */
    private void checkDuplicate(Long enterpriseId, Long employeeId, Integer year, Integer month, Long excludeTargetId) {
        LambdaQueryWrapper<EmployeeSalesTargetDO> wrapper = Wrappers.lambdaQuery(EmployeeSalesTargetDO.class)
                .eq(EmployeeSalesTargetDO::getEnterpriseId, enterpriseId)
                .eq(EmployeeSalesTargetDO::getEmployeeId, employeeId)
                .eq(EmployeeSalesTargetDO::getYear, year)
                .eq(EmployeeSalesTargetDO::getMonth, month);
        if (excludeTargetId != null) {
            wrapper.ne(EmployeeSalesTargetDO::getTargetId, excludeTargetId);
        }
        if (mapper.selectCount(wrapper) > 0) {
            throw new IllegalArgumentException("该员工该年该月已设置业绩目标，请勿重复添加");
        }
    }
}
