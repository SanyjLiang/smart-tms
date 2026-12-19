package com.zeroone.star.employee.vo;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.project.vo.j1.employee.DepartmentTreeVO;
import org.junit.jupiter.api.DisplayName;
import org.junit.jupiter.api.Test;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：部门 VO 序列化测试，确保雪花 ID 以字符串输出，避免 JS 精度丢失。
 * </p>
 *
 * @author gffish
 * @version 1.0.0
 */
class DepartmentVOSerializationTest {

    @Test
    @DisplayName("部门树 VO 的所有雪花 ID 均序列化为字符串")
    void departmentIdsAreSerializedAsStrings() throws Exception {
        DepartmentTreeVO vo = new DepartmentTreeVO();
        vo.setDepartmentId(1900000000000000128L);
        vo.setManagerId(1900000000000000001L);
        vo.setParentId(1900000000000000002L);
        vo.setEnterpriseId(1900000000000000003L);
        vo.setPreId(1900000000000000004L);
        vo.setNextId(1900000000000000005L);
        vo.setSelfAndAllChildrenIdList(List.of(1900000000000000128L, 1900000000000000129L));

        String json = new ObjectMapper().writeValueAsString(vo);

        assertTrue(json.contains("\"departmentId\":\"1900000000000000128\""));
        assertTrue(json.contains("\"managerId\":\"1900000000000000001\""));
        assertTrue(json.contains("\"parentId\":\"1900000000000000002\""));
        assertTrue(json.contains("\"enterpriseId\":\"1900000000000000003\""));
        assertTrue(json.contains("\"preId\":\"1900000000000000004\""));
        assertTrue(json.contains("\"nextId\":\"1900000000000000005\""));
        assertTrue(json.contains(
                "\"selfAndAllChildrenIdList\":[\"1900000000000000128\",\"1900000000000000129\"]"));
    }
}
